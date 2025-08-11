#ifndef LEDCONTROL_H
#define LEDCONTROL_H

#include "Particle.h"
#include "SPI.h"

// 7-Segment ASCII Lookup Table
const static byte charTable[128] = {
    126,48,109,121,51,91,95,112,
    127,123,119,31,13,61,79,71,
    0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,
    0,0,0,0,128,1,128,0,
    126,48,109,121,51,91,95,112,
    127,123,0,0,0,0,0,0,#ifndef LEDCONTROL_H
#define LEDCONTROL_H

#include "Particle.h"

// Opcodes for MAX7219/MAX7221
#define OP_NOOP        0
#define OP_DIGIT0      1
#define OP_DIGIT1      2
#define OP_DIGIT2      3
#define OP_DIGIT3      4
#define OP_DIGIT4      5
#define OP_DIGIT5      6
#define OP_DIGIT6      7
#define OP_DIGIT7      8
#define OP_DECODEMODE  9
#define OP_INTENSITY   10
#define OP_SCANLIMIT   11
#define OP_SHUTDOWN    12
#define OP_DISPLAYTEST 15

class LedControl {
public:
    LedControl(int dataPin, int clkPin, int csPin, int numDevices = 1);
    int getDeviceCount();
    void shutdown(int addr, bool b);
    void setScanLimit(int addr, int limit);
    void setIntensity(int addr, int intensity);
    void clearDisplay(int addr);
    void setLed(int addr, int row, int column, bool state);
    void setRow(int addr, int row, byte value);
    void setColumn(int addr, int col, byte value);
    void setDigit(int addr, int digit, byte value, bool dp);
    void setChar(int addr, int digit, char value, bool dp);

private:
    void spiTransfer(int addr, byte opcode, byte data);

    byte spidata[16];
    byte status[64];
    int SPI_CS;
    int SPI_MOSI;
    int SPI_CLK;
    int maxDevices;
    bool useHardwareSPI;
};

#endif

    0,119,31,13,61,79,71,0,
    55,0,0,0,14,0,0,0,
    103,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,8,
    0,119,31,13,61,79,71,0,
    55,0,0,0,14,0,0,0,
    103,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0
};

class LedControl {
    private:
        byte spidata[16];   // Data buffer for SPI shifting
        byte status[64];    // Keep track of LED states per device
        int SPI_CS;         // Chip Select pin
        int maxDevices;     // Number of cascaded devices

        void spiTransfer(int addr, byte opcode, byte data);

    public:
        // Constructor
        LedControl(int dataPin, int clkPin, int csPin, int numDevices = 1);

        // Get number of devices
        int getDeviceCount();

        // Power down / up device
        void shutdown(int addr, bool status);

        // Set number of digits/rows active
        void setScanLimit(int addr, int limit);

        // Set brightness (0..15)
        void setIntensity(int addr, int intensity);

        // Clear display
        void clearDisplay(int addr);

        // Set individual LED (row, col)
        void setLed(int addr, int row, int col, boolean state);

        // Set all LEDs in a row (via bit pattern)
        void setRow(int addr, int row, byte value);

        // Set all LEDs in a column (via bit pattern)
        void setColumn(int addr, int col, byte value);

        // Display hex digit (0-F) at digit position, optional decimal point
        void setDigit(int addr, int digit, byte value, boolean dp);

        // Display ASCII character at digit position, optional decimal point
        void setChar(int addr, int digit, char value, boolean dp);
};

#endif
