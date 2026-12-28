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

// Static vars
static int EPD_ON = 0; // 1 = on, 0 = off

// 400x300 B&W UC8276C panel driver (CrowPanel 4.2" V1.2 / green-sticker revision)
GxEPD2_BW<GxEPD2_420_SE0420NQ04, GxEPD2_420_SE0420NQ04::HEIGHT> display(
    GxEPD2_420_SE0420NQ04(EPD_CS, EPD_DC, EPD_RST, EPD_BUSY));

void init_display() {
	pinMode(EPD_PWR, OUTPUT);
	digitalWrite(EPD_PWR, HIGH);
	delay(20); // Tiny delay just to allow the power to arrive before SPI
	SPI.begin(EPD_SCK, -1, EPD_MOSI, EPD_CS);
	display.init(115200, true, 10, false);
	display.setFullWindow(); // Drawing on the full display
	EPD_ON = 1;
}

void kill_display() {
	display.hibernate(); // Graceful shutdown
	display.end(); // Stops SPI
	digitalWrite(EPD_PWR, LOW); // Kill power
	EPD_ON = 0;
}

// Draws text to the screen, returns duration in ms or 0 on error.
unsigned long draw_text(const String& text) {
	if (EPD_ON == 0) {
		Serial.print("ERR: Tried to draw with display powered off.\n");
		return 0;
	}
	unsigned long start = millis();

	display.firstPage(); // Sets page = 0 and clears buffer to 0xFF (white)
	do { // Not needed as we can fit the entire display in memory, but do-while is convention here
		display.setFont(&FreeMonoBold18pt7b);
		display.setTextColor(GxEPD_BLACK);
		display.setCursor(0, 20);
		display.print(text.c_str());
	} while(display.nextPage());

	return millis() - start;
}

void setup() {
	Serial.begin(115200, SERIAL_8N1);
	delay(500);
	Serial.print("Setting up display...\n");

	init_display();

	// Read BUSY line
	pinMode(EPD_BUSY, INPUT);
	int idle = digitalRead(EPD_BUSY);
	Serial.printf("IDLE = %d\n", idle);

	draw_text("Waiting for input...");
}

void loop() {
	if (Serial.available() > 0) {
		String input = Serial.readStringUntil('\n');
		input.trim();

		if (input.isEmpty()) {
			return;
		} else if (input.equalsIgnoreCase("/off")) {
			if (EPD_ON == 0) {
				Serial.print("Display already off.\n");
				return;
			}
			kill_display();
			Serial.print("Killed display\n");
		} else if (input.equalsIgnoreCase("/on")) {
			if (EPD_ON == 1) {
				Serial.print("Display already on.\n");
				return;
			}
			init_display();
			Serial.print("Powered on display\n");
		} else {
			Serial.printf("Received: '%s'\n", input.c_str());
			unsigned long duration = draw_text(input);
			Serial.printf("Display took %lums\n", duration);
		}
	}
}
