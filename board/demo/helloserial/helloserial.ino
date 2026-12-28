// Small program showing "Hello World" and tick counting via UART-USB
//
// arduino-cli monitor --config 115200

void setup() {
	Serial.begin(115200);
	delay(1000);
	Serial.println("Hello World! ESP32-S3 booted.");
}

void loop() {
	static int count = 0;
	Serial.printf("Tick %d\n", count++);
	delay(2000);
}
