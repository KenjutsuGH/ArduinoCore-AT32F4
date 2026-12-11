/**
  **************************************************************************
  * @file     at32f402_405_clock.c
  * @brief    system clock config program (T007, AT32F405 board)
  *           Based on Artery's AT32F402/405 clock code (wk_system_clock_config
  *           in the WeAct board's 01-CDC example, firmware library v2.1.5),
  *           with the PLL values taken from the board's CPU speed menu.
  **************************************************************************
  *                       Copyright notice & Disclaimer
  *
  * The software Board Support Package (BSP) that is made available to
  * download from Artery official website is the copyrighted work of Artery.
  * Artery authorizes customers to use, copy, and distribute the BSP
  * software and its related documentation for the purpose of design and
  * development in conjunction with Artery microcontrollers. Use of the
  * software is governed by this copyright notice and the following disclaimer.
  *
  * THIS SOFTWARE IS PROVIDED ON "AS IS" BASIS WITHOUT WARRANTIES,
  * GUARANTEES OR REPRESENTATIONS OF ANY KIND. ARTERY EXPRESSLY DISCLAIMS,
  * TO THE FULLEST EXTENT PERMITTED BY LAW, ALL EXPRESS, IMPLIED OR
  * STATUTORY OR OTHER WARRANTIES, GUARANTEES OR REPRESENTATIONS,
  * INCLUDING BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY,
  * FITNESS FOR A PARTICULAR PURPOSE, OR NON-INFRINGEMENT.
  *
  **************************************************************************
  */

#ifdef AT32F402_405_SERIES

/* includes ------------------------------------------------------------------*/
#include "at32f402_405_clock.h"

/*
 * PLL values come from the board's "CPU speed" menu (boards.txt, build.clock_flags):
 *   AT32_PLL_NS  multiplier (31..500)
 *   AT32_PLL_FP  system clock post-divider (1, 2, 4, 6, ... 30)
 *   AT32_PLL_FU  USB clock post-divider (11, 12, 13, 14, 16, 18, 20)
 * The pre-divider is 1: the 12 MHz crystal goes straight in.
 *   sclk = HEXT / MS * NS / FP,  pllu = HEXT / MS * NS / FU = 48 MHz
 * Limits (RM AT32F402_405 v2.02, 4.1.1 and CRM_PLLCFG):
 *   2 MHz <= HEXT / MS <= 16 MHz,  500 MHz <= HEXT / MS * NS <= 1000 MHz
 */
#if !defined(AT32_PLL_NS) || !defined(AT32_PLL_FP) || !defined(AT32_PLL_FU)
#error "AT32_PLL_NS, AT32_PLL_FP and AT32_PLL_FU come from the CPU speed menu (boards.txt build.clock_flags)"
#endif

#define AT32_PLL_MS         1
#define AT32_CAT_(a, b)     a##b
#define AT32_CAT(a, b)      AT32_CAT_(a, b)
#define AT32_PLL_VCO        (HEXT_VALUE / AT32_PLL_MS * AT32_PLL_NS)

_Static_assert(HEXT_VALUE / AT32_PLL_MS >= 2000000U && HEXT_VALUE / AT32_PLL_MS <= 16000000U,
               "PLL input must be 2 to 16 MHz");
_Static_assert(AT32_PLL_VCO >= 500000000U && AT32_PLL_VCO <= 1000000000U,
               "PLL VCO must be 500 to 1000 MHz");
_Static_assert(AT32_PLL_VCO / AT32_PLL_FP == F_CPU, "PLL output does not match F_CPU");
_Static_assert(AT32_PLL_VCO / AT32_PLL_FU == 48000000U, "PLLU (USB) must be 48 MHz");
_Static_assert(F_CPU <= 216000000L, "AT32F405 runs at 216 MHz at most");

/* Flash wait states: one per 32 MHz of system clock (RM 5.8.1, FLASH_PSR WTCYC) */
#define AT32_FLASH_WAIT     ((uint32_t)((F_CPU - 1) / 32000000L))

/* LDO: 1.2 V (reset value) allows up to 192 MHz, 1.3 V up to 216 MHz (datasheet table 15) */
#if F_CPU > 192000000L
#  define AT32_LDO_OUTPUT   PWC_LDO_OUTPUT_1V3
#else
#  define AT32_LDO_OUTPUT   PWC_LDO_OUTPUT_1V2
#endif

/**
  * @brief  system clock config program
  * @note   the clock settings:
  *         - system clock source = pll (hext 12 MHz, pre-divider 1)
  *         - sclk                = 12 MHz * AT32_PLL_NS / AT32_PLL_FP (menu)
  *         - pllu                = 48 MHz (for a later USB stage)
  *         - ahbdiv              = 1   (ahbclk  = sclk)
  *         - apb2div             = 1   (apb2clk = sclk, at most 216 MHz)
  *         - apb1div             = 2   (apb1clk = sclk / 2, at most 120 MHz)
  *         Order as in RM 3.5 "LDO output voltage regulation": LDO and flash wait
  *         states are set while the system clock is still HICK.
  * @param  none
  * @retval none
  */
void system_clock_config(void)
{
  /* reset crm: system clock back to hick */
  crm_reset();

  /* config ldo voltage */
  crm_periph_clock_enable(CRM_PWC_PERIPH_CLOCK, TRUE);
  pwc_ldo_output_voltage_set(AT32_LDO_OUTPUT);

  /* config flash psr register */
  flash_psr_set(AT32_FLASH_WAIT);

  /* enable hext */
  crm_clock_source_enable(CRM_CLOCK_SOURCE_HEXT, TRUE);

  /* wait till hext is ready */
  while(crm_hext_stable_wait() == ERROR)
  {
  }

  /* config pll clock resource */
  crm_pll_config(CRM_PLL_SOURCE_HEXT, AT32_PLL_NS, AT32_PLL_MS, AT32_CAT(CRM_PLL_FP_, AT32_PLL_FP));

  /* config pllu div */
  crm_pllu_div_set(AT32_CAT(CRM_PLL_FU_, AT32_PLL_FU));

  /* enable pll */
  crm_clock_source_enable(CRM_CLOCK_SOURCE_PLL, TRUE);

  /* wait till pll is ready */
  while(crm_flag_get(CRM_PLL_STABLE_FLAG) != SET)
  {
  }

  /* config ahbclk */
  crm_ahb_div_set(CRM_AHB_DIV_1);

  /* config apb2clk, the maximum frequency of APB2 clock is 216 MHz */
  crm_apb2_div_set(CRM_APB2_DIV_1);

  /* config apb1clk, the maximum frequency of APB1 clock is 120 MHz */
  crm_apb1_div_set(CRM_APB1_DIV_2);

  /* enable auto step mode */
  crm_auto_step_mode_enable(TRUE);

  /* select pll as system clock source */
  crm_sysclk_switch(CRM_SCLK_PLL);

  /* wait till pll is used as system clock source */
  while(crm_sysclk_switch_status_get() != CRM_SCLK_PLL)
  {
  }

  /* disable auto step mode */
  crm_auto_step_mode_enable(FALSE);

  /* update system_core_clock global variable */
  system_core_clock_update();
}

#endif /* AT32F402_405_SERIES */
