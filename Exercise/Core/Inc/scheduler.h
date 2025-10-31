/*
 * scheduler.h
 *
 *  Created on: Oct 31, 2025
 *      Author: Admin
 */

#ifndef INC_SCHEDULER_H_
#define INC_SCHEDULER_H_

#include <stdint.h>

typedef struct{
	void (*pTask)(void); // ham can thuc hien
	uint32_t Delay; //counter
	uint32_t Period;
	uint8_t  Runme; //timer_flag

	uint32_t TaskID;
}sTasks;

#define SCH_MAX_TASKS 40
#define TICK 10

void SCH_Init(void);

void SCH_Add_Task(void (*pFunction)(), uint32_t DELAY, uint32_t PERIOD); //setTimer

void SCH_Update(void); // timerRun

void SCH_Dispatch_Tasks(void); // check flag

void SCH_Delete_Task(uint32_t taskID);


#endif /* INC_SCHEDULER_H_ */
