/*
 * Pin map for the WeAct AT32F405 48-pin core board (AT32F405CCT7), T007.
 *
 * Order and size follow Pin_TypeDef in cores/arduino/libcore/gpio.h: ports A, B, C, D
 * and F, 16 pins each (the F405 has no GPIOE or GPIOG). Pins the LQFP48 package does
 * not have keep their slot so PA0..PF15 keep their numbers.
 *
 * Source: WeAct-AT32F405CxTx_Coreboard_V10 schematic (one page): U1A pin list, LED D1
 * (zone A7, VDD33 - R1 - D1 - PC13, so active low), KEY SW2 (zone A4, VDD33 to BOOT0
 * with R3 5.1k to GND). PF11 is BOOT0 during reset and a GPIO after it (datasheet
 * table 9, note 7).
 *
 * Timer and ADC columns are empty for now: PWM and analogRead are a later stage
 * (README, "AT32F405 board").
 */
#include "libcore/gpio.h"

const PinInfo_TypeDef PIN_MAP[PIN_MAX] =
{
    /* GPIOx, TIMx, ADCx, GPIO_Pin_x, TimerChannel, ADC_Channel */

    {GPIOA, NULL, NULL,  GPIO_Pin_0, 0, ADC_CHANNEL_X}, /* PA0: on the board */
    {GPIOA, NULL, NULL,  GPIO_Pin_1, 0, ADC_CHANNEL_X}, /* PA1: on the board */
    {GPIOA, NULL, NULL,  GPIO_Pin_2, 0, ADC_CHANNEL_X}, /* PA2: USART2 TX (Serial2) */
    {GPIOA, NULL, NULL,  GPIO_Pin_3, 0, ADC_CHANNEL_X}, /* PA3: USART2 RX (Serial2) */
    {GPIOA, NULL, NULL,  GPIO_Pin_4, 0, ADC_CHANNEL_X}, /* PA4: on the board */
    {GPIOA, NULL, NULL,  GPIO_Pin_5, 0, ADC_CHANNEL_X}, /* PA5: on the board */
    {GPIOA, NULL, NULL,  GPIO_Pin_6, 0, ADC_CHANNEL_X}, /* PA6: on the board */
    {GPIOA, NULL, NULL,  GPIO_Pin_7, 0, ADC_CHANNEL_X}, /* PA7: on the board */
    {GPIOA, NULL, NULL,  GPIO_Pin_8, 0, ADC_CHANNEL_X}, /* PA8: on the board */
    {GPIOA, NULL, NULL,  GPIO_Pin_9, 0, ADC_CHANNEL_X}, /* PA9: USART1 TX (Serial) */
    {GPIOA, NULL, NULL, GPIO_Pin_10, 0, ADC_CHANNEL_X}, /* PA10: USART1 RX (Serial) */
    {GPIOA, NULL, NULL, GPIO_Pin_11, 0, ADC_CHANNEL_X}, /* PA11: on the board */
    {GPIOA, NULL, NULL, GPIO_Pin_12, 0, ADC_CHANNEL_X}, /* PA12: on the board */
    {GPIOA, NULL, NULL, GPIO_Pin_13, 0, ADC_CHANNEL_X}, /* PA13: SWDIO */
    {GPIOA, NULL, NULL, GPIO_Pin_14, 0, ADC_CHANNEL_X}, /* PA14: SWCLK */
    {GPIOA, NULL, NULL, GPIO_Pin_15, 0, ADC_CHANNEL_X}, /* PA15: on the board */

    {GPIOB, NULL, NULL,  GPIO_Pin_0, 0, ADC_CHANNEL_X}, /* PB0: on the board */
    {GPIOB, NULL, NULL,  GPIO_Pin_1, 0, ADC_CHANNEL_X}, /* PB1: on the board */
    {GPIOB, NULL, NULL,  GPIO_Pin_2, 0, ADC_CHANNEL_X}, /* PB2: on the board */
    {GPIOB, NULL, NULL,  GPIO_Pin_3, 0, ADC_CHANNEL_X}, /* PB3: on the board */
    {GPIOB, NULL, NULL,  GPIO_Pin_4, 0, ADC_CHANNEL_X}, /* PB4: on the board */
    {GPIOB, NULL, NULL,  GPIO_Pin_5, 0, ADC_CHANNEL_X}, /* PB5: on the board */
    {GPIOB, NULL, NULL,  GPIO_Pin_6, 0, ADC_CHANNEL_X}, /* PB6: on the board */
    {GPIOB, NULL, NULL,  GPIO_Pin_7, 0, ADC_CHANNEL_X}, /* PB7: on the board */
    {GPIOB, NULL, NULL,  GPIO_Pin_8, 0, ADC_CHANNEL_X}, /* PB8: on the board */
    {GPIOB, NULL, NULL,  GPIO_Pin_9, 0, ADC_CHANNEL_X}, /* PB9: on the board */
    {GPIOB, NULL, NULL, GPIO_Pin_10, 0, ADC_CHANNEL_X}, /* PB10: on the board */
    {GPIOB, NULL, NULL, GPIO_Pin_11, 0, ADC_CHANNEL_X}, /* PB11: not on LQFP48 */
    {GPIOB, NULL, NULL, GPIO_Pin_12, 0, ADC_CHANNEL_X}, /* PB12: on the board */
    {GPIOB, NULL, NULL, GPIO_Pin_13, 0, ADC_CHANNEL_X}, /* PB13: on the board */
    {GPIOB, NULL, NULL, GPIO_Pin_14, 0, ADC_CHANNEL_X}, /* PB14: not on LQFP48 */
    {GPIOB, NULL, NULL, GPIO_Pin_15, 0, ADC_CHANNEL_X}, /* PB15: not on LQFP48 */

    {GPIOC, NULL, NULL,  GPIO_Pin_0, 0, ADC_CHANNEL_X}, /* PC0: not on LQFP48 */
    {GPIOC, NULL, NULL,  GPIO_Pin_1, 0, ADC_CHANNEL_X}, /* PC1: not on LQFP48 */
    {GPIOC, NULL, NULL,  GPIO_Pin_2, 0, ADC_CHANNEL_X}, /* PC2: not on LQFP48 */
    {GPIOC, NULL, NULL,  GPIO_Pin_3, 0, ADC_CHANNEL_X}, /* PC3: not on LQFP48 */
    {GPIOC, NULL, NULL,  GPIO_Pin_4, 0, ADC_CHANNEL_X}, /* PC4: not on LQFP48 */
    {GPIOC, NULL, NULL,  GPIO_Pin_5, 0, ADC_CHANNEL_X}, /* PC5: not on LQFP48 */
    {GPIOC, NULL, NULL,  GPIO_Pin_6, 0, ADC_CHANNEL_X}, /* PC6: not on LQFP48 */
    {GPIOC, NULL, NULL,  GPIO_Pin_7, 0, ADC_CHANNEL_X}, /* PC7: not on LQFP48 */
    {GPIOC, NULL, NULL,  GPIO_Pin_8, 0, ADC_CHANNEL_X}, /* PC8: not on LQFP48 */
    {GPIOC, NULL, NULL,  GPIO_Pin_9, 0, ADC_CHANNEL_X}, /* PC9: not on LQFP48 */
    {GPIOC, NULL, NULL, GPIO_Pin_10, 0, ADC_CHANNEL_X}, /* PC10: not on LQFP48 */
    {GPIOC, NULL, NULL, GPIO_Pin_11, 0, ADC_CHANNEL_X}, /* PC11: not on LQFP48 */
    {GPIOC, NULL, NULL, GPIO_Pin_12, 0, ADC_CHANNEL_X}, /* PC12: not on LQFP48 */
    {GPIOC, NULL, NULL, GPIO_Pin_13, 0, ADC_CHANNEL_X}, /* PC13: LED D1 (blue), active low */
    {GPIOC, NULL, NULL, GPIO_Pin_14, 0, ADC_CHANNEL_X}, /* PC14: on the board */
    {GPIOC, NULL, NULL, GPIO_Pin_15, 0, ADC_CHANNEL_X}, /* PC15: on the board */

    {GPIOD, NULL, NULL,  GPIO_Pin_0, 0, ADC_CHANNEL_X}, /* PD0: not on LQFP48 */
    {GPIOD, NULL, NULL,  GPIO_Pin_1, 0, ADC_CHANNEL_X}, /* PD1: not on LQFP48 */
    {GPIOD, NULL, NULL,  GPIO_Pin_2, 0, ADC_CHANNEL_X}, /* PD2: not on LQFP48 */
    {GPIOD, NULL, NULL,  GPIO_Pin_3, 0, ADC_CHANNEL_X}, /* PD3: not on LQFP48 */
    {GPIOD, NULL, NULL,  GPIO_Pin_4, 0, ADC_CHANNEL_X}, /* PD4: not on LQFP48 */
    {GPIOD, NULL, NULL,  GPIO_Pin_5, 0, ADC_CHANNEL_X}, /* PD5: not on LQFP48 */
    {GPIOD, NULL, NULL,  GPIO_Pin_6, 0, ADC_CHANNEL_X}, /* PD6: not on LQFP48 */
    {GPIOD, NULL, NULL,  GPIO_Pin_7, 0, ADC_CHANNEL_X}, /* PD7: not on LQFP48 */
    {GPIOD, NULL, NULL,  GPIO_Pin_8, 0, ADC_CHANNEL_X}, /* PD8: not on LQFP48 */
    {GPIOD, NULL, NULL,  GPIO_Pin_9, 0, ADC_CHANNEL_X}, /* PD9: not on LQFP48 */
    {GPIOD, NULL, NULL, GPIO_Pin_10, 0, ADC_CHANNEL_X}, /* PD10: not on LQFP48 */
    {GPIOD, NULL, NULL, GPIO_Pin_11, 0, ADC_CHANNEL_X}, /* PD11: not on LQFP48 */
    {GPIOD, NULL, NULL, GPIO_Pin_12, 0, ADC_CHANNEL_X}, /* PD12: not on LQFP48 */
    {GPIOD, NULL, NULL, GPIO_Pin_13, 0, ADC_CHANNEL_X}, /* PD13: not on LQFP48 */
    {GPIOD, NULL, NULL, GPIO_Pin_14, 0, ADC_CHANNEL_X}, /* PD14: not on LQFP48 */
    {GPIOD, NULL, NULL, GPIO_Pin_15, 0, ADC_CHANNEL_X}, /* PD15: not on LQFP48 */

    {GPIOF, NULL, NULL,  GPIO_Pin_0, 0, ADC_CHANNEL_X}, /* PF0: 12 MHz crystal */
    {GPIOF, NULL, NULL,  GPIO_Pin_1, 0, ADC_CHANNEL_X}, /* PF1: 12 MHz crystal */
    {GPIOF, NULL, NULL,  GPIO_Pin_2, 0, ADC_CHANNEL_X}, /* PF2: not on LQFP48 */
    {GPIOF, NULL, NULL,  GPIO_Pin_3, 0, ADC_CHANNEL_X}, /* PF3: not on LQFP48 */
    {GPIOF, NULL, NULL,  GPIO_Pin_4, 0, ADC_CHANNEL_X}, /* PF4: not on LQFP48 */
    {GPIOF, NULL, NULL,  GPIO_Pin_5, 0, ADC_CHANNEL_X}, /* PF5: not on LQFP48 */
    {GPIOF, NULL, NULL,  GPIO_Pin_6, 0, ADC_CHANNEL_X}, /* PF6: on the board */
    {GPIOF, NULL, NULL,  GPIO_Pin_7, 0, ADC_CHANNEL_X}, /* PF7: on the board */
    {GPIOF, NULL, NULL,  GPIO_Pin_8, 0, ADC_CHANNEL_X}, /* PF8: not on LQFP48 */
    {GPIOF, NULL, NULL,  GPIO_Pin_9, 0, ADC_CHANNEL_X}, /* PF9: not on LQFP48 */
    {GPIOF, NULL, NULL, GPIO_Pin_10, 0, ADC_CHANNEL_X}, /* PF10: not on LQFP48 */
    {GPIOF, NULL, NULL, GPIO_Pin_11, 0, ADC_CHANNEL_X}, /* PF11: BOOT0 / KEY SW2, HIGH when pressed */
    {GPIOF, NULL, NULL, GPIO_Pin_12, 0, ADC_CHANNEL_X}, /* PF12: not on LQFP48 */
    {GPIOF, NULL, NULL, GPIO_Pin_13, 0, ADC_CHANNEL_X}, /* PF13: not on LQFP48 */
    {GPIOF, NULL, NULL, GPIO_Pin_14, 0, ADC_CHANNEL_X}, /* PF14: not on LQFP48 */
    {GPIOF, NULL, NULL, GPIO_Pin_15, 0, ADC_CHANNEL_X}, /* PF15: not on LQFP48 */
};
