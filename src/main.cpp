#include "Arduino.h"
#include "MCP23017.h"
#include <Wire.h>

// MCP Configuration
MCP23017 MCP(0x20);

// Key matrix
const int MATRIX_ROW_COUNT = 3;
const int MATRIX_COL_COUNT = 4;
const uint8_t MATRIX_ROWS[MATRIX_ROW_COUNT] = {
	0,
	1,
	2,
};
const uint8_t MATRIX_COLS[MATRIX_COL_COUNT] = {
	3,
	4,
	5,
	6,
};

const uint8_t MATRIX_PORT = 0;
const uint8_t MATRIX_INPUT_MASK = 0b00011110;
const uint8_t MATRIX_OUTPUT_MASK = 0b11100000;

// Should we read the keypad on the next loop?
bool readKeypad = false;

void isrKeypad() {
	readKeypad = true;
}

void setup() {
	Serial.begin(115200);
	Wire.begin();

	delay(2000);

	Serial.println("Hello,World");

	// initialize LED digital pin as an output.
	pinMode(LED_BUILTIN, OUTPUT);

	// Set up the MCP
	while (!MCP.begin(false)) {
		// TODO: SETUP FAILED: Show user?
		digitalWrite(LED_BUILTIN, HIGH);

		Serial.println("MCP Failed. Retrying in 1 second");

		delay(1000);
	}

	digitalWrite(LED_BUILTIN, LOW);
	Serial.println("MCP Success");

	// Set up key matrix pins
	MCP.pinMode8(MATRIX_PORT, MATRIX_OUTPUT_MASK); // 0-2 output, 3-7 input
	// MCP.setPullup8(MATRIX_PORT, MATRIX_INPUT_MASK);

	// TODO: Figure out why this works but setPullup8 doesn't
	MCP.pinMode1(3, INPUT_PULLUP);
	MCP.pinMode1(4, INPUT_PULLUP);
	MCP.pinMode1(5, INPUT_PULLUP);
	MCP.pinMode1(6, INPUT_PULLUP);

	// Write all outputs high (outputs rest at high)
	// MCP.write8(MATRIX_PORT, MATRIX_OUTPUT_MASK);

	// TODO: Figure out why this works but write8 doesn't
	MCP.write1(0, HIGH);
	MCP.write1(1, HIGH);
	MCP.write1(2, HIGH);

	// Set up the MCP interrupt pins
	MCP.enableInterrupt(3, CHANGE);
	MCP.enableInterrupt(4, CHANGE);
	MCP.enableInterrupt(5, CHANGE);
	MCP.enableInterrupt(6, CHANGE);

	// TODO: Get interrupts working
	// pinMode(MCP_PIN_IRQA, INPUT_PULLUP);
	// pinMode(MCP_PIN_IRQB, INPUT_PULLUP);
	// attachInterrupt(digitalPinToInterrupt(MCP_PIN_IRQA), isrKeypad, CHANGE);

	MCP.write1(0, LOW);
	MCP.write1(1, LOW);
	MCP.write1(2, LOW);
}

void loop() {
	bool buttonPressed = false;

	for (int row = 0; row < 3; row++) {
		// TODO: Get this working with write8 instead
		MCP.write1(row, LOW);
		delay(10);
		uint8_t active = MCP.read8(MATRIX_PORT) >> 3;
		for (int col = 0; col < 4; col++) {
			if (!(active & (1 << col))) {
				buttonPressed = true;
				Serial.print(row);
				Serial.print(", ");
				Serial.println(col);
			}
		}
		MCP.write1(row, HIGH);
	}

	Serial.println();

	digitalWrite(LED_BUILTIN, buttonPressed);

	delay(500);

	// digitalWrite(LED_BUILTIN, digitalRead(MCP_PIN_IRQA));

	// if (readKeypad) {
	// 	Serial.println("test");
	// 	readKeypad = false;
	//
	// 	MCP.getInterruptCaptureRegister8(0); // clear the interrupt
	// }
}
