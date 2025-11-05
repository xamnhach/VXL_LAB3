/*
 * led_display.c
 *
 *  Created on: Oct 27, 2025
 *      Author: Admin
 */
#include "main.h"
#include "input_processing.h"
#include "traffic.h"
#include "timer.h"
#include "display7seg.h"

extern uint8_t traffic_reset_flag;//to reset after change

#define INIT            0
#define RED1_GREEN2     1
#define RED1_AMBER2     2
#define GREEN1_RED2     3
#define AMBER1_RED2     4

static uint8_t state = INIT;
static int counter1 = 0;   // remaining time for road1
static int counter2 = 0;   // remaining time for road2

//change this when change timer to 100ms (divide by 10)
int x0 = 1000;

void fsm_traffic_light(void) {
	if (traffic_reset_flag) {
	    state = INIT;
	    traffic_reset_flag = 0;
	    return;  // skip this cycle to allow reset cleanly
	}

	/* ===== Edit-Mode Displays and LED blinking ===== */
	if (mode == MODE_MOD_RED) {
	    display_2digit_road1(edit_value);   // show value
	    display_2digit_road2(2);            // show mode = 02
	    return;
	}

	if (mode == MODE_MOD_AMBER) {
	    display_2digit_road1(edit_value);
	    display_2digit_road2(3);            // mode 03
	    return;
	}

	if (mode == MODE_MOD_GREEN) {
	    display_2digit_road1(edit_value);
	    display_2digit_road2(4);            // mode 04
	    return;
	}

    if (mode != 1) return;  // run only in normal mode

	switch (state) {
		case INIT:
			// Red1 ON, Green2 ON
			HAL_GPIO_WritePin(RED1_GPIO_Port, RED1_Pin, RESET);
			HAL_GPIO_WritePin(GREEN2_GPIO_Port, GREEN2_Pin, RESET);

			// Red2, Amber1, Amber2, Green1 OFF
			HAL_GPIO_WritePin(RED2_GPIO_Port, RED2_Pin, SET);
			HAL_GPIO_WritePin(AMBER1_GPIO_Port, AMBER1_Pin, SET);
			HAL_GPIO_WritePin(AMBER2_GPIO_Port, AMBER2_Pin, SET);
			HAL_GPIO_WritePin(GREEN1_GPIO_Port, GREEN1_Pin, SET);

			counter1 = duration_red;
			counter2 = duration_green;
			setTimer0(x0);  // 1s tick
			state = RED1_GREEN2;
			break;

		case RED1_GREEN2:
			// Red1 ON, Green2 ON
			HAL_GPIO_WritePin(RED1_GPIO_Port, RED1_Pin, RESET);
			HAL_GPIO_WritePin(GREEN2_GPIO_Port, GREEN2_Pin, RESET);

			// Others OFF
			HAL_GPIO_WritePin(GREEN1_GPIO_Port, GREEN1_Pin, SET);
			HAL_GPIO_WritePin(AMBER1_GPIO_Port, AMBER1_Pin, SET);
			HAL_GPIO_WritePin(RED2_GPIO_Port, RED2_Pin, SET);
			HAL_GPIO_WritePin(AMBER2_GPIO_Port, AMBER2_Pin, SET);

			if (timer0_flag) {
				counter1--;
				counter2--;
				setTimer0(x0);
			}
			if (counter2 <= 0) {
				counter2 = duration_amber;
				state = RED1_AMBER2;
			}
			break;

		case RED1_AMBER2:
			// Red1 ON, Amber2 ON
			HAL_GPIO_WritePin(RED1_GPIO_Port, RED1_Pin, RESET);
			HAL_GPIO_WritePin(AMBER2_GPIO_Port, AMBER2_Pin, RESET);

			// Others OFF
			HAL_GPIO_WritePin(RED2_GPIO_Port, RED2_Pin, SET);
			HAL_GPIO_WritePin(AMBER1_GPIO_Port, AMBER1_Pin, SET);
			HAL_GPIO_WritePin(GREEN1_GPIO_Port, GREEN1_Pin, SET);
			HAL_GPIO_WritePin(GREEN2_GPIO_Port, GREEN2_Pin, SET);

			if (timer0_flag) {
				counter1--;
				counter2--;
				setTimer0(x0);
			}
			if (counter2 <= 0) {
				counter1 = duration_green;
				counter2 = duration_red;
				state = GREEN1_RED2;
			}
			break;

		case GREEN1_RED2:
			// Green1 ON, Red2 ON
			HAL_GPIO_WritePin(GREEN1_GPIO_Port, GREEN1_Pin, RESET);
			HAL_GPIO_WritePin(RED2_GPIO_Port, RED2_Pin, RESET);

			// Others OFF
			HAL_GPIO_WritePin(RED1_GPIO_Port, RED1_Pin, SET);
			HAL_GPIO_WritePin(AMBER1_GPIO_Port, AMBER1_Pin, SET);
			HAL_GPIO_WritePin(AMBER2_GPIO_Port, AMBER2_Pin, SET);
			HAL_GPIO_WritePin(GREEN2_GPIO_Port, GREEN2_Pin, SET);

			if (timer0_flag) {
				counter1--;
				counter2--;
				setTimer0(x0);
			}
			if (counter1 <= 0) {
				counter1 = duration_amber;
//				counter2 = duration_red;
				state = AMBER1_RED2;
			}
			break;

		case AMBER1_RED2:
			// Amber1 ON, Red2 ON
			HAL_GPIO_WritePin(AMBER1_GPIO_Port, AMBER1_Pin, RESET);
			HAL_GPIO_WritePin(RED2_GPIO_Port, RED2_Pin, RESET);

			// Others OFF
			HAL_GPIO_WritePin(RED1_GPIO_Port, RED1_Pin, SET);
			HAL_GPIO_WritePin(GREEN1_GPIO_Port, GREEN1_Pin, SET);
			HAL_GPIO_WritePin(AMBER2_GPIO_Port, AMBER2_Pin, SET);
			HAL_GPIO_WritePin(GREEN2_GPIO_Port, GREEN2_Pin, SET);

			if (timer0_flag) {
				counter1--;
				counter2--;
				setTimer0(x0);
			}
			if (counter1 <= 0) {
				counter1 = duration_red;
				counter2 = duration_green;
				state = RED1_GREEN2;
			}
			break;
	}

    display_2digit_road1(counter1);
    display_2digit_road2(counter2);

}



