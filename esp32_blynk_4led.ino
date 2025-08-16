#define BLYNK_TEMPLATE_ID "TMPL5aAjovid2"
#define BLYNK_TEMPLATE_NAME "BRO"
#define BLYNK_AUTH_TOKEN "dtKyBANszyZjFxDl2VQJOxh79hA2Dg31"

#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

#define DOWN 18
#define RIGHT 2
#define LEFT 4
#define UP 19

#define DONUTLEFT 34
#define DONUTRIGHT 35

#define MODE 23

char ssid[] = "VTRedmi";
char pass[] = "1234567890";

volatile bool ledStates[4] = {false, false, false, false};
BlynkTimer timer;

volatile bool modeVal = 0;
volatile bool donutLeftVal = 0;
volatile bool donutRightVal = 0;

void updateDisplay() {
    display.clearDisplay();
    display.display();
    display.setTextSize(1);      
    display.setTextColor(SSD1306_WHITE); 
    display.setCursor(0, 0);     

    display.println("** BRO Status **");
    //display.println(" \n ");
    display.printf("MODE  : %s\n", modeVal ? "MANUAL" : "AUTONOMUS");
    display.printf("UP    : %s\n", ledStates[3] ? "ON" : "OFF");
    display.printf("DOWN  : %s\n", ledStates[0] ? "ON" : "OFF");
    display.printf("LEFT  : %s\n", ledStates[2] ? "ON" : "OFF");
    display.printf("RIGHT : %s\n", ledStates[1] ? "ON" : "OFF");
    display.printf("DONUT : %s\n", donutLeftVal ? "DONUTLEFT" : ( donutRightVal ? "DONUTRIGHT" : "OFF"));


    display.display();
}

BLYNK_WRITE(V0) { ledStates[0] = param.asInt(); digitalWrite(DOWN, ledStates[0]); updateDisplay(); }
BLYNK_WRITE(V1) { ledStates[1] = param.asInt(); digitalWrite(RIGHT, ledStates[1]); updateDisplay(); }
BLYNK_WRITE(V2) { ledStates[2] = param.asInt(); digitalWrite(LEFT, ledStates[2]); updateDisplay(); }
BLYNK_WRITE(V3) { ledStates[3] = param.asInt(); digitalWrite(UP, ledStates[3]); updateDisplay(); }
BLYNK_WRITE(V4) { modeVal = param.asInt(); digitalWrite(MODE, modeVal); updateDisplay(); }
BLYNK_WRITE(V5) { donutLeftVal = param.asInt(); digitalWrite(DONUTLEFT, donutLeftVal); updateDisplay(); }
BLYNK_WRITE(V6) { donutRightVal = param.asInt(); digitalWrite(DONUTRIGHT, donutRightVal); updateDisplay(); }


BLYNK_CONNECTED() {
    //Blynk.setProperty(V3, "offImageUrl", "https://static-image.nyc3.cdn.digitaloceanspaces.com/general/fte/congratulations.png");
    //Blynk.setProperty(V3, "onImageUrl",  "https://static-image.nyc3.cdn.digitaloceanspaces.com/general/fte/congratulations_pressed.png");
    //Blynk.setProperty(V3, "url", "https://docs.blynk.io/en/getting-started/what-do-i-need-to-blynk/how-quickstart-device-was-made");

    //Blynk.syncVirtual(V0, V1, V2, V3, V4);  // Syncs the current LED states
}

void myTimerEvent() {
    //Blynk.virtualWrite(V2, millis() / 1000);
    //toggleLEDs();
}

void setup() {
    Serial.begin(115200);
    Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

    pinMode(DOWN, OUTPUT);
    pinMode(RIGHT, OUTPUT);
    pinMode(LEFT, OUTPUT);
    pinMode(UP, OUTPUT);
    pinMode(MODE, OUTPUT);

    pinMode(DONUTLEFT, OUTPUT);
    pinMode(DONUTRIGHT, OUTPUT);

    digitalWrite(DOWN, 0);
    digitalWrite(UP, 0);
    digitalWrite(LEFT, 0);
    digitalWrite(RIGHT, 0);
    digitalWrite(MODE, 0);

    digitalWrite(DONUTLEFT, 0);
    digitalWrite(DONUTRIGHT, 0);

    //Blynk.virtualWrite(V0, LOW);
    //Blynk.virtualWrite(V1, LOW);
    //Blynk.virtualWrite(V2, LOW); 
    //Blynk.virtualWrite(V3, LOW);
    //Blynk.virtualWrite(V4, LOW);

    Wire.begin(21, 22);

    if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
        Serial.println(F("SSD1306 allocation failed"));
        for (;;);
    } else {
        Serial.println(" SSD1306 allocated");
    }

    display.display();
    delay(2000);
    updateDisplay();
    //delay(2000); 
    //display.clearDisplay();

    //timer.setInterval(1000L, myTimerEvent);
}

void loop() {
    Blynk.run();
    //timer.run();
}
