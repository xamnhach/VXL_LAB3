/*
 * timer.c
 *
 *  Created on: Oct 27, 2025
 *      Author: Admin
 */
#include "main.h"
#include "input_reading.h"
#include "timer.h"

#define HARDWARE_INTERUPT 10 //if change TIM2 to 1ms or 10ms just change this one number (in ms)

int timer0_counter = 0;
int timer0_flag = 0;

int timer1_counter = 0;
int timer1_flag = 0;

int timer2_counter = 0;
int timer2_flag = 0;

int TIMER_CYCLE = 10; // base is 10ms

void setTimer0(int duration) {
    timer0_counter = duration / TIMER_CYCLE;
    timer0_flag = 0;
}

void setTimer1(int duration) {
    timer1_counter = duration / TIMER_CYCLE;
    timer1_flag = 0;
}

void setTimer2(int duration) {
    timer2_counter = duration / TIMER_CYCLE;
    timer2_flag = 0;
}

void timer_run(void) {
    // Timer0
    if (timer0_counter > 0) {
        timer0_counter--;
        if (timer0_counter == 0) timer0_flag = 1;
    }

    // Timer1
    if (timer1_counter > 0) {
        timer1_counter--;
        if (timer1_counter == 0) timer1_flag = 1;
    }

    // Timer2
    if (timer2_counter > 0) {
        timer2_counter--;
        if (timer2_counter == 0) timer2_flag = 1;
    }
}
//count for hardware interupt
static int count = 0;
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) {
    if (htim->Instance == TIM2) {
    	count += HARDWARE_INTERUPT;
    	if(count >= TIMER_CYCLE){
    		count = 0;
    		timer_run();
    		button_reading();
    	}
    }
}


