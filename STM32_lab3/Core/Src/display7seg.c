/*
 * display7seg.c
 *
 *  Created on: Oct 28, 2025
 *      Author: Admin
 */
#include "main.h"
#include "display7seg.h"

static int led_index1 = 0;
static int led_index2 = 0;//for toggle

void display_one_digit(int num,
    GPIO_TypeDef* seg_a_Port, uint16_t seg_a_Pin,
    GPIO_TypeDef* seg_b_Port, uint16_t seg_b_Pin,
    GPIO_TypeDef* seg_c_Port, uint16_t seg_c_Pin,
    GPIO_TypeDef* seg_d_Port, uint16_t seg_d_Pin,
    GPIO_TypeDef* seg_e_Port, uint16_t seg_e_Pin,
    GPIO_TypeDef* seg_f_Port, uint16_t seg_f_Pin,
    GPIO_TypeDef* seg_g_Port, uint16_t seg_g_Pin)
{
    // Turn all off first
    HAL_GPIO_WritePin(seg_a_Port, seg_a_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(seg_b_Port, seg_b_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(seg_c_Port, seg_c_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(seg_d_Port, seg_d_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(seg_e_Port, seg_e_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(seg_f_Port, seg_f_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(seg_g_Port, seg_g_Pin, GPIO_PIN_SET);

    // Light up segments according to digit
    switch (num) {
      case 0:
        HAL_GPIO_WritePin(seg_a_Port, seg_a_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(seg_b_Port, seg_b_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(seg_c_Port, seg_c_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(seg_d_Port, seg_d_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(seg_e_Port, seg_e_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(seg_f_Port, seg_f_Pin, GPIO_PIN_RESET);
        break;
      case 1:
        HAL_GPIO_WritePin(seg_b_Port, seg_b_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(seg_c_Port, seg_c_Pin, GPIO_PIN_RESET);
        break;
      case 2:
        HAL_GPIO_WritePin(seg_a_Port, seg_a_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(seg_b_Port, seg_b_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(seg_d_Port, seg_d_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(seg_e_Port, seg_e_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(seg_g_Port, seg_g_Pin, GPIO_PIN_RESET);
        break;
      case 3:
        HAL_GPIO_WritePin(seg_a_Port, seg_a_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(seg_b_Port, seg_b_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(seg_c_Port, seg_c_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(seg_d_Port, seg_d_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(seg_g_Port, seg_g_Pin, GPIO_PIN_RESET);
        break;
      case 4:
        HAL_GPIO_WritePin(seg_b_Port, seg_b_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(seg_c_Port, seg_c_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(seg_f_Port, seg_f_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(seg_g_Port, seg_g_Pin, GPIO_PIN_RESET);
        break;
      case 5:
        HAL_GPIO_WritePin(seg_a_Port, seg_a_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(seg_c_Port, seg_c_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(seg_d_Port, seg_d_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(seg_f_Port, seg_f_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(seg_g_Port, seg_g_Pin, GPIO_PIN_RESET);
        break;
      case 6:
        HAL_GPIO_WritePin(seg_a_Port, seg_a_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(seg_c_Port, seg_c_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(seg_d_Port, seg_d_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(seg_e_Port, seg_e_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(seg_f_Port, seg_f_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(seg_g_Port, seg_g_Pin, GPIO_PIN_RESET);
        break;
      case 7:
        HAL_GPIO_WritePin(seg_a_Port, seg_a_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(seg_b_Port, seg_b_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(seg_c_Port, seg_c_Pin, GPIO_PIN_RESET);
        break;
      case 8:
        HAL_GPIO_WritePin(seg_a_Port, seg_a_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(seg_b_Port, seg_b_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(seg_c_Port, seg_c_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(seg_d_Port, seg_d_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(seg_e_Port, seg_e_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(seg_f_Port, seg_f_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(seg_g_Port, seg_g_Pin, GPIO_PIN_RESET);
        break;
      case 9:
        HAL_GPIO_WritePin(seg_a_Port, seg_a_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(seg_b_Port, seg_b_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(seg_c_Port, seg_c_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(seg_d_Port, seg_d_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(seg_f_Port, seg_f_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(seg_g_Port, seg_g_Pin, GPIO_PIN_RESET);
        break;
    }
}


void display_2digit_road1(int num) {
    int tens = num / 10;
    int ones = num % 10;

    HAL_GPIO_WritePin(EN0_GPIO_Port, EN0_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(EN1_GPIO_Port, EN1_Pin, GPIO_PIN_SET);

    if (led_index1 == 0) {
        HAL_GPIO_WritePin(EN0_GPIO_Port, EN0_Pin, GPIO_PIN_RESET);
        display_one_digit(tens,
            a0_GPIO_Port, a0_Pin,
            a1_GPIO_Port, a1_Pin,
            a2_GPIO_Port, a2_Pin,
            a3_GPIO_Port, a3_Pin,
            a4_GPIO_Port, a4_Pin,
            a5_GPIO_Port, a5_Pin,
            a6_GPIO_Port, a6_Pin);
    } else {
        HAL_GPIO_WritePin(EN1_GPIO_Port, EN1_Pin, GPIO_PIN_RESET);
        display_one_digit(ones,
            a0_GPIO_Port, a0_Pin,
            a1_GPIO_Port, a1_Pin,
            a2_GPIO_Port, a2_Pin,
            a3_GPIO_Port, a3_Pin,
            a4_GPIO_Port, a4_Pin,
            a5_GPIO_Port, a5_Pin,
            a6_GPIO_Port, a6_Pin);
    }
    led_index1 = 1 - led_index1;
}

void display_2digit_road2(int num) {
    int tens = num / 10;
    int ones = num % 10;

    HAL_GPIO_WritePin(EN2_GPIO_Port, EN2_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(EN3_GPIO_Port, EN3_Pin, GPIO_PIN_SET);

    if (led_index2 == 0) {
        HAL_GPIO_WritePin(EN2_GPIO_Port, EN2_Pin, GPIO_PIN_RESET);
        display_one_digit(tens,
            b0_GPIO_Port, b0_Pin,
            b1_GPIO_Port, b1_Pin,
            b2_GPIO_Port, b2_Pin,
            b3_GPIO_Port, b3_Pin,
            b4_GPIO_Port, b4_Pin,
            b5_GPIO_Port, b5_Pin,
            b6_GPIO_Port, b6_Pin);
    } else {
        HAL_GPIO_WritePin(EN3_GPIO_Port, EN3_Pin, GPIO_PIN_RESET);
        display_one_digit(ones,
            b0_GPIO_Port, b0_Pin,
            b1_GPIO_Port, b1_Pin,
            b2_GPIO_Port, b2_Pin,
            b3_GPIO_Port, b3_Pin,
            b4_GPIO_Port, b4_Pin,
            b5_GPIO_Port, b5_Pin,
            b6_GPIO_Port, b6_Pin);
    }
    led_index2 = 1 - led_index2;
}


