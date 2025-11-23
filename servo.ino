/* ESP32: Two-servos auto-sweep with visual display
   - Servo X -> GPIO25
   - Servo Y -> GPIO26
   - TFT: CS=5, DC=21, RST=4, MOSI=23, SCLK=18 (ST7735 Software SPI)
   - Servos powered from external 5V, connect external GND to ESP32 GND
*/

#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include <ESP32Servo.h>
#include <SPI.h>

// Pins
#define SERVO_X_PIN 25
#define SERVO_Y_PIN 26

// TFT pins (Software SPI)
#define TFT_CS 5
#define TFT_DC 21
#define TFT_RST 4
#define TFT_MOSI 23
#define TFT_SCLK 18
Adafruit_ST7735 tft = Adafruit_ST7735(TFT_CS, TFT_DC, TFT_MOSI, TFT_SCLK, TFT_RST);

// Servo limits
const int SERVO_MIN = 60;
const int SERVO_MAX = 120;
const int SERVO_CENTER = 90;

// Auto mode params
const int AUTO_MIN = 60;
const int AUTO_MAX = 120;
const float AUTO_SPEED = 3.0;            // degrees per update (much faster)
const unsigned long AUTO_UPDATE_MS = 20; // Update faster

// Objects
Servo servoX, servoY;

// State
volatile int angleX = SERVO_CENTER;
volatile int angleY = SERVO_CENTER;

float autoPosX = SERVO_CENTER;
float autoPosY = SERVO_CENTER;
float autoDirX = 1.0, autoDirY = -1.0; // sweep direction
unsigned long lastAutoMs = 0;
unsigned long lastUIms = 0;

// Helpers
int clampServo(int a)
{
    if (a < SERVO_MIN)
        return SERVO_MIN;
    if (a > SERVO_MAX)
        return SERVO_MAX;
    return a;
}

// ----- Radial Matrix Effect (expands from center outward) -----
void radialMatrixBootAnimation()
{
    const int screenW = tft.width();
    const int screenH = tft.height();
    const int centerX = screenW / 2;
    const int centerY = screenH / 2;
    const int numRays = 30; // Number of character rays expanding outward

    // Each ray has: angle, distance from center, character, speed
    float rayAngle[numRays];
    float rayDist[numRays];
    char rayChar[numRays];
    float raySpeed[numRays];

    // Initialize rays
    for (int i = 0; i < numRays; i++)
    {
        rayAngle[i] = (i * 2 * PI) / numRays; // Evenly distributed angles
        rayDist[i] = 0;                       // Start from center
        rayChar[i] = random(33, 126);
        raySpeed[i] = random(20, 40) / 10.0; // Speed of expansion
    }

    tft.fillScreen(ST77XX_BLACK);
    tft.setTextSize(1);

    // Expanding matrix effect - run for ~2 seconds
    unsigned long startTime = millis();
    while (millis() - startTime < 2000)
    {
        // Draw expanding rays
        for (int i = 0; i < numRays; i++)
        {
            // Calculate position based on angle and distance
            int x = centerX + (int)(rayDist[i] * cos(rayAngle[i]));
            int y = centerY + (int)(rayDist[i] * sin(rayAngle[i]));

            // Only draw if within screen bounds
            if (x >= 0 && x < screenW && y >= 0 && y < screenH)
            {
                // Draw bright green char at head
                tft.setTextColor(ST77XX_WHITE);
                tft.setCursor(x, y);
                tft.write(rayChar[i]);

                // Draw fading trail behind
                for (int trail = 1; trail <= 4; trail++)
                {
                    float trailDist = rayDist[i] - (trail * 6);
                    if (trailDist > 0)
                    {
                        int tx = centerX + (int)(trailDist * cos(rayAngle[i]));
                        int ty = centerY + (int)(trailDist * sin(rayAngle[i]));

                        if (tx >= 0 && tx < screenW && ty >= 0 && ty < screenH)
                        {
                            uint16_t fadeColor = tft.color565(0, 255 - (trail * 60), 0);
                            tft.setTextColor(fadeColor);
                            tft.setCursor(tx, ty);
                            tft.write(random(33, 126));
                        }
                    }
                }
            }

            // Move ray outward
            rayDist[i] += raySpeed[i];

            // Reset ray if it goes off screen
            float maxDist = sqrt(screenW * screenW + screenH * screenH) / 2;
            if (rayDist[i] > maxDist)
            {
                rayDist[i] = 0;
                rayChar[i] = random(33, 126);
                raySpeed[i] = random(20, 40) / 10.0;
            }
        }

        delay(40);
    }

    // Fade to black with implosion effect
    for (int fade = 0; fade < 5; fade++)
    {
        tft.fillCircle(centerX, centerY, (5 - fade) * 20, ST77XX_BLACK);
        delay(80);
    }
    tft.fillScreen(ST77XX_BLACK);

    // Display SERVO CONTROL logo
    tft.setTextSize(2);
    tft.setTextColor(ST77XX_GREEN);

    // Glitch effect - flash a few times
    for (int i = 0; i < 3; i++)
    {
        tft.setCursor(15, screenH / 2 - 30);
        tft.print("SERVO");
        delay(80);
        tft.fillRect(15, screenH / 2 - 30, 120, 16, ST77XX_BLACK);
        delay(40);
    }

    tft.setCursor(18, screenH / 2 - 30);
    tft.setTextColor(ST77XX_GREEN);
    tft.print("SERVO");

    // Version with cyan accent
    tft.setTextSize(1);
    tft.setTextColor(ST77XX_CYAN);
    tft.setCursor(85, screenH / 2 - 10);
    tft.print("V2");

    // Subtitle
    tft.setTextSize(1);
    tft.setTextColor(ST77XX_WHITE);
    tft.setCursor(30, screenH / 2 + 5);
    tft.print("Auto Control");

    // Boot sequence text
    delay(600);
    tft.setTextColor(ST77XX_GREEN);
    int bootY = screenH / 2 + 20;

    const char *bootMsgs[] = {
        "> Init ESP32...",
        "> Display ready...",
        "> Servos init...",
        "> Auto mode...",
        "> System up."};

    for (int i = 0; i < 5; i++)
    {
        tft.setCursor(5, bootY);
        tft.print(bootMsgs[i]);
        bootY += 10;
        delay(150);
    }

    delay(400);
    tft.fillScreen(ST77XX_BLACK);
}

// ----- Draw a bar graph -----
void drawBar(int x, int y, int value, int minVal, int maxVal, uint16_t color, const char *label)
{
    const int barWidth = 70;
    const int barHeight = 10;

    // Clamp value to range
    if (value < minVal)
        value = minVal;
    if (value > maxVal)
        value = maxVal;

    // Map value to bar width
    float normalized = (float)(value - minVal) / (float)(maxVal - minVal);
    int fillWidth = (int)(normalized * barWidth);

    // Draw bar outline
    tft.drawRect(x, y, barWidth, barHeight, ST77XX_WHITE);

    // Fill bar
    if (fillWidth > 0)
    {
        tft.fillRect(x + 1, y + 1, fillWidth - 1, barHeight - 2, color);
    }
    // Clear remaining portion
    if (fillWidth < barWidth)
    {
        tft.fillRect(x + fillWidth, y + 1, barWidth - fillWidth - 1, barHeight - 2, ST77XX_BLACK);
    }

    // Draw label
    tft.setTextSize(1);
    tft.setTextColor(ST77XX_WHITE);
    tft.setCursor(x + barWidth + 3, y + 1);
    tft.print(label);
}

// ----- Draw visual servo representation -----
void drawServoVisual(int x, int y, int angle, uint16_t color, const char *label)
{
    // Draw servo box
    const int boxSize = 20;
    tft.drawRect(x, y, boxSize, boxSize, ST77XX_WHITE);

    // Calculate servo arm position (angle relative to center)
    // Map servo angle (60-120) to visual angle (0-180)
    int centerX = x + boxSize / 2;
    int centerY = y + boxSize / 2;
    float angleRad = (angle - 90) * PI / 180.0; // Convert to radians, relative to center
    int armLength = 8;
    int armX = centerX + (int)(armLength * cos(angleRad));
    int armY = centerY + (int)(armLength * sin(angleRad));

    // Clear previous arm
    tft.fillRect(x + 1, y + 1, boxSize - 2, boxSize - 2, ST77XX_BLACK);

    // Draw center dot
    tft.fillCircle(centerX, centerY, 2, ST77XX_WHITE);

    // Draw arm
    tft.drawLine(centerX, centerY, armX, armY, color);

    // Draw label
    tft.setTextSize(1);
    tft.setTextColor(ST77XX_YELLOW);
    tft.setCursor(x, y - 10);
    tft.print(label);
}

// ----- Display servo data -----
void displayServoData()
{
    // Header
    tft.fillRect(0, 0, tft.width(), 12, ST77XX_BLACK);
    tft.setCursor(2, 2);
    tft.setTextSize(1);
    tft.setTextColor(ST77XX_YELLOW);
    tft.print("SERVO CONTROL LIVE");

    // Mode indicator
    int yPos = 18;
    tft.fillRect(0, yPos, tft.width(), 10, ST77XX_BLACK);
    tft.setCursor(2, yPos);
    tft.setTextSize(1);
    tft.setTextColor(ST77XX_CYAN);
    tft.print("MODE: AUTO SWEEP");

    // Servo X section
    yPos = 35;
    tft.fillRect(0, yPos, 40, 10, ST77XX_BLACK);
    tft.setCursor(2, yPos);
    tft.setTextColor(ST77XX_GREEN);
    tft.print("X:");
    tft.setTextColor(ST77XX_WHITE);
    char buf[10];
    snprintf(buf, sizeof(buf), "%3d", angleX);
    tft.print(buf);
    tft.print((char)247); // degree symbol
    drawBar(45, yPos, angleX, SERVO_MIN, SERVO_MAX, ST77XX_RED, "");

    // Visual representation X
    drawServoVisual(130, yPos - 5, angleX, ST77XX_RED, "");

    // Servo Y section
    yPos += 20;
    tft.fillRect(0, yPos, 40, 10, ST77XX_BLACK);
    tft.setCursor(2, yPos);
    tft.setTextColor(ST77XX_GREEN);
    tft.print("Y:");
    tft.setTextColor(ST77XX_WHITE);
    snprintf(buf, sizeof(buf), "%3d", angleY);
    tft.print(buf);
    tft.print((char)247); // degree symbol
    drawBar(45, yPos, angleY, SERVO_MIN, SERVO_MAX, ST77XX_BLUE, "");

    // Visual representation Y
    drawServoVisual(130, yPos - 5, angleY, ST77XX_BLUE, "");

    // Status section
    yPos = 85;
    tft.fillRect(0, yPos, tft.width(), 40, ST77XX_BLACK);
    tft.setCursor(2, yPos);
    tft.setTextSize(1);
    tft.setTextColor(ST77XX_CYAN);
    tft.print("STATUS:");

    yPos += 12;
    tft.setCursor(2, yPos);
    tft.setTextColor(ST77XX_GREEN);
    tft.print("X Dir: ");
    tft.setTextColor(ST77XX_WHITE);
    tft.print(autoDirX > 0 ? "FWD" : "REV");

    yPos += 10;
    tft.setCursor(2, yPos);
    tft.setTextColor(ST77XX_GREEN);
    tft.print("Y Dir: ");
    tft.setTextColor(ST77XX_WHITE);
    tft.print(autoDirY > 0 ? "FWD" : "REV");
}

void setup()
{
    Serial.begin(115200);
    delay(100);
    Serial.println("Servo Auto Control (ST7735) starting");

    // TFT init for ST7735
    tft.initR(INITR_BLACKTAB); // Use INITR_BLACKTAB, INITR_REDTAB, or INITR_GREENTAB based on your display
    tft.setRotation(1);        // Landscape mode (160x128 after rotation)
    tft.setTextWrap(false);

    Serial.print("Screen dimensions: ");
    Serial.print(tft.width());
    Serial.print(" x ");
    Serial.println(tft.height());

    // Show radial matrix boot animation
    radialMatrixBootAnimation();

    // Servo attach
    servoX.attach(SERVO_X_PIN);
    servoY.attach(SERVO_Y_PIN);
    angleX = SERVO_CENTER;
    angleY = SERVO_CENTER;
    servoX.write(angleX);
    servoY.write(angleY);

    Serial.println("Servos initialized!");
    Serial.println("Auto sweep mode active");

    lastAutoMs = millis();
    lastUIms = millis();

    delay(500);
    tft.fillScreen(ST77XX_BLACK);
}

// Serial command handling (optional debug)
// Commands:
//  P  - print current status
void processSerial()
{
    static String line = "";
    while (Serial.available())
    {
        char c = (char)Serial.read();
        if (c == '\n' || c == '\r')
        {
            if (line.length() > 0)
            {
                char cmd = toupper(line.charAt(0));
                if (cmd == 'P')
                {
                    Serial.printf("X=%d Y=%d dirX=%.1f dirY=%.1f\n", angleX, angleY, autoDirX, autoDirY);
                }
            }
            line = "";
        }
        else
        {
            line += c;
            if (line.length() > 20)
                line = line.substring(0, 20);
        }
    }
}

void updateAuto()
{
    unsigned long now = millis();
    if (now - lastAutoMs < AUTO_UPDATE_MS)
        return;
    float dt = (now - lastAutoMs) / 1000.0f;
    lastAutoMs = now;

    // simple ping-pong sweep for each axis
    autoPosX += autoDirX * AUTO_SPEED;
    if (autoPosX > AUTO_MAX)
    {
        autoPosX = AUTO_MAX;
        autoDirX = -autoDirX;
    }
    if (autoPosX < AUTO_MIN)
    {
        autoPosX = AUTO_MIN;
        autoDirX = -autoDirX;
    }
    autoPosY += autoDirY * AUTO_SPEED * 0.8;
    if (autoPosY > AUTO_MAX)
    {
        autoPosY = AUTO_MAX;
        autoDirY = -autoDirY;
    }
    if (autoPosY < AUTO_MIN)
    {
        autoPosY = AUTO_MIN;
        autoDirY = -autoDirY;
    }

    angleX = clampServo((int)round(autoPosX));
    angleY = clampServo((int)round(autoPosY));
    servoX.write(angleX);
    servoY.write(angleY);
}

void loop()
{
    unsigned long now = millis();

    // Serial (optional debug)
    processSerial();

    // Auto mode always active
    updateAuto();

    // UI update at 20Hz
    if (now - lastUIms > 50)
    {
        displayServoData();
        lastUIms = now;

        // Also print to serial for debugging
        Serial.print("X: ");
        Serial.print(angleX);
        Serial.print(" deg, Y: ");
        Serial.print(angleY);
        Serial.println(" deg");
    }
}
