// Example usage for LEDControl_max7219 library by Alex Lont.
#include "LEDControl_max7219.h"

// Pins for LED Segment
#define DIN D3 // Data In
#define CLK D2 // Clock
#define DISPLAY_CS D6  // Chip Select
#define Segments 1
#define digitsPerSegment 4
#define positionOffset 0
unsigned long delaytime=250;
LedControl lc(DIN, CLK, DISPLAY_CS, Segments);

void setup() {
  // // Configure the LED Display
  lc.shutdown(0, false); // Wake up the display
  lc.setIntensity(0, 8); // Set brightness level (0 is min,  // 15 is max)
  lc.clearDisplay(0); // Clear display register

}
// will put this in library
void displayNumber(int number) {
    int digit;
    Log.info("Setting LEDs to %d", number);
    for (int i = 0; i < digitsPerSegment; i++) {
        digit = number % 10;
        lc.setDigit(0, i, digit, false);
        number /= 10;
    }
}

void loop() {
    result = random(0, 1000); // Simulate ADC reading for testing
    displayNumber(result); // Display the number on the LED segment
    delay(delaytime); // Wait for a while before the next update
}
