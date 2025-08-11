#include "LedControl-MAX7219-MAX7221.h"
#include "Particle.h"
#include "SPI.h"

const byte charTable[] = {
    0x7E,0x30,0x6D,0x79,0x33,0x5B,0x5F,0x70,
    0x7F,0x7B, // 0-9
    // You can expand this with more ASCII characters as needed
};

LedControl::LedControl(int dataPin, int clkPin, int csPin, int numDevices) {
    SPI_CS = csPin;
    SPI_MOSI = dataPin;
    SPI_CLK = clkPin;

    useHardwareSPI = (dataPin == MOSI && clkPin == SCK);

    if (numDevices <= 0 || numDevices > 8)
        numDevices = 8;
    maxDevices = numDevices;

    pinMode(SPI_CS, OUTPUT);
    digitalWrite(SPI_CS, HIGH);

    if (useHardwareSPI) {
        SPI.begin();  // Start hardware SPI
    } else {
        pinMode(SPI_MOSI, OUTPUT);
        pinMode(SPI_CLK, OUTPUT);
    }

    // Initialize status array
    for (int i = 0; i < 64; i++)
        status[i] = 0x00;

    for (int i = 0; i < maxDevices; i++) {
        spiTransfer(i, OP_DISPLAYTEST, 0);
        setScanLimit(i, 7);
        spiTransfer(i, OP_DECODEMODE, 0);
        clearDisplay(i);
        shutdown(i, true);
    }
}

int LedControl::getDeviceCount() {
    return maxDevices;
}

void LedControl::shutdown(int addr, bool b) {
    if (addr < 0 || addr >= maxDevices)
        return;
    spiTransfer(addr, OP_SHUTDOWN, b ? 0 : 1);
}

void LedControl::setScanLimit(int addr, int limit) {
    if (addr < 0 || addr >= maxDevices)
        return;
    if (limit >= 0 && limit < 8)
        spiTransfer(addr, OP_SCANLIMIT, limit);
}

void LedControl::setIntensity(int addr, int intensity) {
    if (addr < 0 || addr >= maxDevices)
        return;
    if (intensity >= 0 && intensity < 16)
        spiTransfer(addr, OP_INTENSITY, intensity);
}

void LedControl::clearDisplay(int addr) {
    if (addr < 0 || addr >= maxDevices)
        return;
    int offset = addr * 8;
    for (int i = 0; i < 8; i++) {
        status[offset + i] = 0;
        spiTransfer(addr, i + 1, status[offset + i]);
    }
}

void LedControl::setLed(int addr, int row, int column, bool state) {
    if (addr < 0 || addr >= maxDevices)
        return;
    if (row < 0 || row > 7 || column < 0 || column > 7)
        return;

    int offset = addr * 8;
    byte val = 0x80 >> column;
    if (state)
        status[offset + row] |= val;
    else
        status[offset + row] &= ~val;

    spiTransfer(addr, row + 1, status[offset + row]);
}

void LedControl::setRow(int addr, int row, byte value) {
    if (addr < 0 || addr >= maxDevices)
        return;
    if (row < 0 || row > 7)
        return;

    int offset = addr * 8;
    status[offset + row] = value;
    spiTransfer(addr, row + 1, status[offset + row]);
}

void LedControl::setColumn(int addr, int col, byte value) {
    if (addr < 0 || addr >= maxDevices)
        return;
    if (col < 0 || col > 7)
        return;

    for (int row = 0; row < 8; row++) {
        byte val = (value >> (7 - row)) & 0x01;
        setLed(addr, row, col, val);
    }
}

void LedControl::setDigit(int addr, int digit, byte value, bool dp) {
    if (addr < 0 || addr >= maxDevices)
        return;
    if (digit < 0 || digit > 7 || value > 15)
        return;

    int offset = addr * 8;
    byte v = charTable[value];
    if (dp)
        v |= 0x80;

    status[offset + digit] = v;
    spiTransfer(addr, digit + 1, v);
}

void LedControl::setChar(int addr, int digit, char value, bool dp) {
    if (addr < 0 || addr >= maxDevices)
        return;
    if (digit < 0 || digit > 7)
        return;

    int offset = addr * 8;
    byte index = (byte)value;
    if (index > 127)
        index = 32;  // fallback to space

    byte v = charTable[index];
    if (dp)
        v |= 0x80;

    status[offset + digit] = v;
    spiTransfer(addr, digit + 1, v);
}

void LedControl::spiTransfer(int addr, byte opcode, byte data) {
    int offset = addr * 2;
    int maxbytes = maxDevices * 2;

    for (int i = 0; i < maxbytes; i++)
        spidata[i] = 0;

    spidata[offset + 1] = opcode;
    spidata[offset] = data;

    digitalWrite(SPI_CS, LOW);

    if (useHardwareSPI) {
        for (int i = maxbytes; i > 0; i--) {
            SPI.transfer(spidata[i - 1]);
        }
    } else {
        for (int i = maxbytes; i > 0; i--) {
            byte val = spidata[i - 1];
            for (int bit = 7; bit >= 0; bit--) {
                digitalWrite(SPI_CLK, LOW);
                digitalWrite(SPI_MOSI, (val & (1 << bit)) ? HIGH : LOW);
                digitalWrite(SPI_CLK, HIGH);
            }
        }
    }

    digitalWrite(SPI_CS, HIGH);
}
