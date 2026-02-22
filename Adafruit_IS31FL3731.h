#ifndef _ADAFRUIT_IS31FL3731_H_
#define _ADAFRUIT_IS31FL3731_H_

#include <Adafruit_GFX.h>
#include <Adafruit_I2CDevice.h>
#include <Arduino.h>

#define ISSI_ADDR_DEFAULT 0x74

#define ISSI_REG_CONFIG 0x00
#define ISSI_REG_CONFIG_PICTUREMODE 0x00
#define ISSI_REG_CONFIG_AUTOPLAYMODE 0x08
#define ISSI_REG_CONFIG_AUDIOPLAYMODE 0x18

#define ISSI_CONF_PICTUREMODE 0x00
#define ISSI_CONF_AUTOFRAMEMODE 0x04
#define ISSI_CONF_AUDIOMODE 0x08

#define ISSI_REG_PICTUREFRAME 0x01

#define ISSI_REG_SHUTDOWN 0x0A
#define ISSI_REG_AUDIOSYNC 0x06

#define ISSI_COMMANDREGISTER 0xFD
#define ISSI_BANK_FUNCTIONREG 0x0B // helpfully called 'page nine'

/** Matrix selection for Adafruit_IS31FL3731_Matrix */
enum IS31FL3731_MatrixType {
  IS31_MATRIX_A = 0,   ///< CA1-CA9 only (8x9, 72 LEDs)
  IS31_MATRIX_B = 1,   ///< CB1-CB9 only (8x9, 72 LEDs)
  IS31_MATRIX_BOTH = 2 ///< Both matrices (16x9, 144 LEDs)
};

/**************************************************************************/
/*!
    @brief Constructor for generic IS31FL3731 breakout version
*/
/**************************************************************************/
class Adafruit_IS31FL3731 : public Adafruit_GFX {
public:
  Adafruit_IS31FL3731(uint8_t x = 16, uint8_t y = 9);
  bool begin(uint8_t addr = ISSI_ADDR_DEFAULT, TwoWire *theWire = &Wire);
  void drawPixel(int16_t x, int16_t y, uint16_t color);
  void clear(void);

  void setLEDPWM(uint8_t lednum, uint8_t pwm, uint8_t bank = 0);
  void audioSync(bool sync);
  void setFrame(uint8_t b);
  void displayFrame(uint8_t frame);

protected:
  bool selectBank(uint8_t bank);
  bool writeRegister8(uint8_t bank, uint8_t reg, uint8_t data);
  uint8_t readRegister8(uint8_t bank, uint8_t reg);
  uint8_t _frame; ///< The frame (of 8) we are currently addressing

private:
  Adafruit_I2CDevice *_i2c_dev = NULL;
};

/**************************************************************************/
/*!
    @brief Constructor for FeatherWing IS31FL3731 version
*/
/**************************************************************************/
class Adafruit_IS31FL3731_Wing : public Adafruit_IS31FL3731 {
public:
  Adafruit_IS31FL3731_Wing(void);
  void drawPixel(int16_t x, int16_t y, uint16_t color);
};

/**************************************************************************/
/*!
    @brief Constructor for single-matrix or dual-matrix IS31FL3731 usage.
    Allows addressing Matrix A (8x9), Matrix B (8x9), or Both (16x9).
*/
/**************************************************************************/
class Adafruit_IS31FL3731_Matrix : public Adafruit_IS31FL3731 {
public:
  Adafruit_IS31FL3731_Matrix(IS31FL3731_MatrixType matrix = IS31_MATRIX_A);
  bool begin(uint8_t addr = ISSI_ADDR_DEFAULT, TwoWire *theWire = &Wire);
  void drawPixel(int16_t x, int16_t y, uint16_t color);
  void setPixel(uint8_t pixel, uint8_t brightness);
  uint8_t getNumPixels(void) const;

private:
  IS31FL3731_MatrixType _matrixMode;
};

#endif
