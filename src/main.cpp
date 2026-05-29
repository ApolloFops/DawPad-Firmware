#include "Arduino.h"
#include "MCP23017.h"
#include <Wire.h>

MCP23017 MCP(0x20);

// MCP configuration
const int MCP_PIN_IRQA = D0;
const int MCP_PIN_IRQB = D1;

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
	while (!MCP.begin()) {
		// TODO: SETUP FAILED: Show user?
		digitalWrite(LED_BUILTIN, HIGH);

		Serial.println("MCP Failed. Retrying in 1 second");

		delay(1000);
	}

	digitalWrite(LED_BUILTIN, LOW);
	Serial.println("MCP Success");

	// Set up key matrix pins
	MCP.pinMode8(0, 0x0F); // 1-4 output, 5-8 input
	MCP.setPullup8(0, 0x0F);
	MCP.setPolarity8(0, 0x0F);
	MCP.enableInterrupt8(0, 0x0F, CHANGE);

	// Write all pins high (inputs and outputs both rest at high)
	MCP.write8(0, 0xFF);

	// Set up the MCP interrupt pins
	attachInterrupt(digitalPinToInterrupt(MCP_PIN_IRQA), isrKeypad, CHANGE);
	pinMode(MCP_PIN_IRQA, INPUT_PULLUP);
	pinMode(MCP_PIN_IRQB, INPUT_PULLUP);

	MCP.write1(0, LOW);
}

void loop() {
	// digitalWrite(LED_BUILTIN, HIGH);
	// for (uint8_t row = 0; row < MATRIX_ROW_COUNT; row++) {
	// 	MCP.write1(MATRIX_ROWS[row], LOW);
	//
	// 	Serial.print(MCP.read8(0), BIN);
	//
	// 	// for (uint8_t col = 0; col < MATRIX_COL_COUNT; col++) {
	// 	// 	if (!MCP.read1(MATRIX_COLS[col])) {
	// 	// 		Serial.print(row);
	// 	// 		Serial.print(", ");
	// 	// 		Serial.println(col);
	// 	// 	}
	// 	// }
	//
	// 	MCP.write1(MATRIX_ROWS[row], HIGH);
	// }
	// digitalWrite(LED_BUILTIN, LOW);
	// delay(1000);

	if (readKeypad) {
		Serial.println("test");
		readKeypad = false;
	}
}
