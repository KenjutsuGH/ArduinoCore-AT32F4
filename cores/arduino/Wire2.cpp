/*
 * T015: Wire2 = hardware I2C2 on PB10 (SCL) / PB11 (SDA), AT32F403A only.
 * In its own file so that a sketch using only Wire does not link Wire2.
 * Same licence as Wire.cpp (MIT, see the header there).
 */

#include "Wire.h"

#if !defined(AT32F402_405_SERIES)
TwoWire Wire2(I2C2, WIRE2_SCL_PIN, WIRE2_SDA_PIN);
#endif
