#ifndef AT32F402_405_SERIES /* T007: AT32F403A only; not built for the F405 board yet */
/**
  **************************************************************************
  * @file     at32f403a_407_clock.c
  * @version  v2.0.9
  * @date     2022-04-25
  * @brief    system clock config program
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

/* includes ------------------------------------------------------------------*/
#include "at32f403a_407_clock.h"

/**
  * @brief  system clock config program
  * @note   the PLL settings come from the board's "CPU speed" menu (boards.txt),
  *         passed in by platform.txt as F_PLL_CLOCK_SOURCE, F_PLL_MULT,
  *         F_PLL_OUTPUT_RANGE, F_HEXT_DIV and F_HSI_DIV. The menu uses:
  *         - system clock source = pll (hext, no pre-divider: F_PLL_CLOCK_SOURCE 1)
  *         - hext                = 8000000
  *         - sclk                = hext * pll_mult = 72 to 240 MHz
  *         - ahbdiv              = 1   (ahbclk  = sclk)
  *         - apb2div             = 2   (apb2clk = sclk / 2, at most 120 MHz)
  *         - apb1div             = 2   (apb1clk = sclk / 2, at most 120 MHz)
  *         - pll_range           = GT72MHZ above 72 MHz, LE72MHZ at 72 MHz
  * @param  none
  * @retval none
  */
void system_clock_config(void)
{
  /* reset crm */
  crm_reset();

  #if F_PLL_CLOCK_SOURCE != 0
  crm_clock_source_enable(CRM_CLOCK_SOURCE_HEXT, TRUE);

   /* wait till hext is ready */
  while(crm_hext_stable_wait() == ERROR)
  {
  }
  #endif

  /* config pll clock resource */
  crm_pll_config(F_PLL_CLOCK_SOURCE, F_PLL_MULT, F_PLL_OUTPUT_RANGE);

  #if F_PLL_CLOCK_SOURCE == 2
  /* config hext division */
  crm_hext_clock_div_set(F_HEXT_DIV);
  #elif F_PLL_CLOCK_SOURCE == 0
  /* config hick division (pll source hick) */
  crm_hick_divider_select(F_HSI_DIV);
  #endif

  /* enable pll */
  crm_clock_source_enable(CRM_CLOCK_SOURCE_PLL, TRUE);

  /* wait till pll is ready */
  while(crm_flag_get(CRM_PLL_STABLE_FLAG) != SET)
  {
  }

  /* config ahbclk */
  crm_ahb_div_set(CRM_AHB_DIV_1);

  /* config apb2clk */
  crm_apb2_div_set(CRM_APB2_DIV_2);

  /* config apb1clk */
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
