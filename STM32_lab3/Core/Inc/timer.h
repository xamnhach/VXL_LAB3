/*
 * timer.h
 *
 *  Created on: Oct 27, 2025
 *      Author: Admin
 */

#ifndef INC_TIMER_H_
#define INC_TIMER_H_

// Timer cycle base in ms
extern int TIMER_CYCLE;

// Timer flags
extern int timer0_flag;
extern int timer1_flag;
extern int timer2_flag;

// Functions
void setTimer0(int duration);
void setTimer1(int duration);
void setTimer2(int duration);
void timer_run(void);

#endif /* INC_TIMER_H_ */
