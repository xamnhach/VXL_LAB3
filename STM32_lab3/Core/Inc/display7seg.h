/*
 * display7seg.h
 *
 *  Created on: Oct 28, 2025
 *      Author: Admin
 */

#ifndef INC_DISPLAY7SEG_H_
#define INC_DISPLAY7SEG_H_

void display_one_digit(int num,
    GPIO_TypeDef* seg_a_Port, uint16_t seg_a_Pin,
    GPIO_TypeDef* seg_b_Port, uint16_t seg_b_Pin,
    GPIO_TypeDef* seg_c_Port, uint16_t seg_c_Pin,
    GPIO_TypeDef* seg_d_Port, uint16_t seg_d_Pin,
    GPIO_TypeDef* seg_e_Port, uint16_t seg_e_Pin,
    GPIO_TypeDef* seg_f_Port, uint16_t seg_f_Pin,
    GPIO_TypeDef* seg_g_Port, uint16_t seg_g_Pin);

void display_2digit_road1(int num);
void display_2digit_road2(int num);

#endif /* INC_DISPLAY7SEG_H_ */
