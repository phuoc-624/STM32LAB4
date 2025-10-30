/*
 * scheduler.c
 *
 *  Created on: Oct 30, 2025
 *      Author: Admin
 */

#include "scheduler.h"
sTasks SCH_tasks_G[SCH_MAX_TASKS];
uint8_t current_index_task = 0;

void SCH_Init(void)
{
	current_index_task = 0;
}

void SCH_Add_Task(void (*pFunction)(), uint32_t DELAY, uint32_t PERIOD) //setTimer
{
	if(current_index_task < SCH_MAX_TASKS)
	{
		SCH_tasks_G[current_index_task].pTask = pFunction;
		SCH_tasks_G[current_index_task].Delay = DELAY / TICK;
		SCH_tasks_G[current_index_task].Period = PERIOD / TICK;
		SCH_tasks_G[current_index_task].Runme = 0;
		SCH_tasks_G[current_index_task].TaskID = current_index_task;
		current_index_task++;
	}
}

void SCH_Update(void) // timerRun
{
	for (int i = 0; i < current_index_task; i++)
	{
		if(SCH_tasks_G[i].Delay > 0)
		SCH_tasks_G[i].Delay--;
		else
		{
			SCH_tasks_G[i].Delay = SCH_tasks_G[i].Period;
			SCH_tasks_G[i].Runme += 1;
		}
	}
}

void SCH_Dispatch_Tasks(void) // check flag
{
	for (int i = 0; i < current_index_task; i++)
	{
		if (SCH_tasks_G[i].Runme > 0)
		{
			SCH_tasks_G[i].Runme--;
			(*SCH_tasks_G[i].pTask)();
		}
	}
}

void SCH_Delete_Task(uint32_t ID)
{
	if(ID >= 0 && ID < current_index_task)
	{
		for (int i = ID; i < current_index_task; i++)
		{
			SCH_tasks_G[i].pTask = SCH_tasks_G[i + 1].pTask;
			SCH_tasks_G[i].Delay = SCH_tasks_G[i + 1].Delay;
			SCH_tasks_G[i].Period = SCH_tasks_G[i + 1].Period;
			SCH_tasks_G[i].Runme = SCH_tasks_G[i + 1].Runme;
		}
		SCH_tasks_G[current_index_task].pTask = 0x0000;
		SCH_tasks_G[current_index_task].Delay = 0;
		SCH_tasks_G[current_index_task].Period = 0;
		SCH_tasks_G[current_index_task].Runme = 0;
		SCH_tasks_G[current_index_task].TaskID = 0;
		current_index_task--;
	}
	else if (ID == current_index_task)
	{
		SCH_tasks_G[current_index_task].pTask = 0x0000;
		SCH_tasks_G[current_index_task].Delay = 0;
		SCH_tasks_G[current_index_task].Period = 0;
		SCH_tasks_G[current_index_task].Runme = 0;
		SCH_tasks_G[current_index_task].TaskID = 0;
		current_index_task--;
	}
	else
	{

	}
}
