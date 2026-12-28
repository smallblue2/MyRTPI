#include <SPI.h>
#include <GxEPD2_BW.h>
#include <Fonts/FreeMonoBold18pt7b.h>

// CrowPanel ESP32-S3 4.2" E-Paper HMI (400x300, UC8276C V1.2 revision)
// Pinout & schematics: https://github.com/Elecrow-RD/CrowPanel-ESP32-4.2-E-paper-HMI-Display-with-400-300
// Wiki: https://www.elecrow.com/wiki/index.php?title=CrowPanel_ESP32_E-Paper_HMI_4.2-inch_Display
constexpr int EPD_PWR = 7; // Power MOSFET switch for the E-Paper rail
constexpr int EPD_SCK = 12; // SPI Clock
constexpr int EPD_MOSI = 11; // SPI Data
constexpr int EPD_CS = 45; // SPI Chip Select
constexpr int EPD_DC = 46; // Data / Command Select
constexpr int EPD_RST = 47; // Hardware Reset
constexpr int EPD_BUSY = 48; // Display Busy Status Input

// 400x300 B&W UC8276C panel driver (CrowPanel 4.2" V1.2 / green-sticker revision)
GxEPD2_BW<GxEPD2_420_SE0420NQ04, GxEPD2_420_SE0420NQ04::HEIGHT> display(
    GxEPD2_420_SE0420NQ04(EPD_CS, EPD_DC, EPD_RST, EPD_BUSY));

void setup() {
	Serial.begin(115200);
	delay(500);
	Serial.println("Booted! Powering on E-Paper...");

	// 1. Flip the panel's power switch ON before SPI
	pinMode(EPD_PWR, OUTPUT);
	digitalWrite(EPD_PWR, HIGH);
	delay(20);

	// Diagnostic: check idle BUSY polarity (HIGH = UC8276C, LOW = SSD1683)
	pinMode(EPD_BUSY, INPUT);
	Serial.printf("Idle EPD_BUSY (GPIO %d) = %d\n", EPD_BUSY, digitalRead(EPD_BUSY));

	// 2. Route hardware SPI to the panel's exact pins (MISO = -1 = unused)
	SPI.begin(EPD_SCK, -1, EPD_MOSI, EPD_CS);

	// 3. Initialise the display (Serial baud for timing logs)
	display.init(115200, true, 50, false);
	display.setRotation(0);

	// 4. Draw into the framebuffer and clock it out over SPI
	unsigned long startMs = millis();
	display.setFullWindow();
	display.firstPage(); // Sets _current_page = 0, and clears _buffer to 0xFF (white)
	do { // Somewhat needless do-while as the ESP32-S3 has enough RAM to fit the entire buffer in memory, so we only have one page, but good implementation.
		display.fillScreen(GxEPD_WHITE); // technically redundant, also misleading, this is moreso a 'set the current page buffer to this value'
		display.setFont(&FreeMonoBold18pt7b);
		display.setTextColor(GxEPD_BLACK);
		display.setCursor(70, 155);
		display.print("Hello World!");
	} while (display.nextPage());

	Serial.printf("Full E-Paper refresh took %lu ms\n", millis() - startMs);

	// 5. Put panel to sleep and cut its power (e-ink display)
	display.hibernate(); // Clean shut off, send commands for discharge and deep sleep
	digitalWrite(EPD_PWR, LOW); // Shut off power
	Serial.println("Display powered off.");
}

void loop() {
	// Nothing needed here
}
