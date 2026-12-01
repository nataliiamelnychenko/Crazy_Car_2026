#include <msp430.h>
#include "unity.h"
#include "testHalUSCIB0.h"
#include "halUSCIB0.h"
#include "halGeneral.h"
#include "halUCS.h"

#ifndef UCMODE
#define UCMODE UCMODE_3
#endif

/*  Teiler:  aufgerundet 2 500 000 / 100 000 = 25  -> 100 kHz
 *  Adresse + 1 Byte = 2 * 9 Bit / 100 kHz = 180 us -> Zeitschranke 5 ms
 *
 *  Auf I2C_NO_DEVICE_ADDR darf kein Teilnehmer haengen
 *  (MPU-9250: 0x68/0x69, VL53L1X: 0x29). Busleitungen brauchen Pull-Ups,
 *  sonst meldet sich der Bus dauerhaft belegt.                          */
#define I2C_BR_EXPECTED      ((SMCLK_FREQU + I2C_FREQU - 1) / I2C_FREQU)
#define I2C_TIMEOUT_US       5000
#define I2C_NO_DEVICE_ADDR   0x55

static const unsigned char i2cTxTest[] = {0x00};

/*  Wartet in 1-us-Schritten, solange busy() 1 liefert, hoechstens timeoutUs.
    Liefert 1, wenn das Modul rechtzeitig frei wurde.                        */
static unsigned char waitWhileBusy(unsigned char (*busy)(void), unsigned int timeoutUs)
{
    while (busy() && timeoutUs > 0)
    {
        __delay_cycles(MCLK_FREQU / 1000000UL);     // 1 us
        timeoutUs--;
    }
    return busy() ? 0 : 1;
}

static void writeToMissingDevice(void)
{
    halI2CWrite(I2C_NO_DEVICE_ADDR, i2cTxTest, sizeof(i2cTxTest));
    waitWhileBusy(halI2CBusy, I2C_TIMEOUT_US);
}

// ##### Konfiguration #####

static void i2cIsMaster(void)
{
    TEST_ASSERT_BITS_HIGH(UCMST, UCB0CTL0);
}

static void i2cModeIsSelected(void)
{
    TEST_ASSERT_EQUAL_UINT(UCMODE_3, UCB0CTL0 & UCMODE);
}

static void i2cIsSynchronous(void)
{
    TEST_ASSERT_BITS_HIGH(UCSYNC, UCB0CTL0);
}

static void dividerMatchesBusFrequency(void)
{
    TEST_ASSERT_EQUAL_UINT(I2C_BR_EXPECTED, UCB0BR0 | (UCB0BR1 << 8));
}

// ##### Zustand #####

static void notBusyWhenIdle(void)
{
    TEST_ASSERT_EQUAL_UINT8(0, halI2CBusy());
}

// ##### Fehlerfall: kein Teilnehmer antwortet #####

static void nackSetsError(void)
{
    writeToMissingDevice();
    TEST_ASSERT_EQUAL_UINT8(1, halI2CError());
}

static void nackEndsTransfer(void)
{
    writeToMissingDevice();
    TEST_ASSERT_EQUAL_UINT8(0, halI2CBusy());
}

void testHalUSCIB0Run(void)
{
    RUN_TEST(i2cIsMaster);
    RUN_TEST(i2cModeIsSelected);
    RUN_TEST(i2cIsSynchronous);
    RUN_TEST(dividerMatchesBusFrequency);

    RUN_TEST(notBusyWhenIdle);

    RUN_TEST(nackSetsError);
    RUN_TEST(nackEndsTransfer);
}
