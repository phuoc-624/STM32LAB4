/*
 * scheduler.c
 *
 *  Created on: Oct 31, 2025
 *      Author: Admin
 */

#include "scheduler.h"
sTasks SCH_tasks_G[SCH_MAX_TASKS];
uint8_t current_size_task = 0;
uint32_t delay_update = 0;
void SCH_Init(void)
{
	current_size_task = 0;
}

void SCH_Add_Task(void (*pFunction)(), uint32_t DELAY, uint32_t PERIOD) //setTimer
{

	if(current_size_task == SCH_MAX_TASKS) return;

	uint32_t adjustedDelay = DELAY / TICK;

	int indexImport = 0;
	while (indexImport < current_size_task && adjustedDelay >= SCH_tasks_G[indexImport].Delay)
	{
		adjustedDelay -= SCH_tasks_G[indexImport].Delay;
		indexImport++;
	}
	for (int i = current_size_task; i > indexImport; i--)
	{
		SCH_tasks_G[i] = SCH_tasks_G[i - 1];
		SCH_tasks_G[i].TaskID++;
	}

	SCH_tasks_G[indexImport].pTask = pFunction;
	SCH_tasks_G[indexImport].Delay = adjustedDelay;
	SCH_tasks_G[indexImport].Period = PERIOD / TICK;
	SCH_tasks_G[indexImport].Runme = 0;
	SCH_tasks_G[indexImport].TaskID = 0;

	if (current_size_task != 0 && indexImport < current_size_task) SCH_tasks_G[indexImport + 1].Delay -= adjustedDelay;
	current_size_task++;
}

void SCH_Update(void) // timerRun
{
	if (current_size_task > 0)
	{
		if(SCH_tasks_G[0].Delay > 0)
		SCH_tasks_G[0].Delay--;
		else
		SCH_tasks_G[0].Runme += 1;
	}
}

void SCH_Dispatch_Tasks(void) // check flag
{
	if (current_size_task == 0) return;

	if (SCH_tasks_G[0].Runme > 0)
	{
		int i = 1;
        while(SCH_tasks_G[i].Delay == 0)
        {
            SCH_tasks_G[i].Runme++;
            i++;
        }
	}
	while (SCH_tasks_G[0].Runme > 0)
	{
		SCH_tasks_G[0].Runme--;
		(*SCH_tasks_G[0].pTask)();
		if(SCH_tasks_G[0].Period == 0) SCH_Delete_Task(0);
		else
		{
			sTasks tmp;
			tmp.pTask = SCH_tasks_G[0].pTask;
			tmp.Period = SCH_tasks_G[0].Period;
			SCH_Delete_Task(0);
			SCH_Add_Task(tmp.pTask, tmp.Period * TICK, tmp.Period * TICK);
		}
	}
}

void SCH_Delete_Task(uint32_t taskID)
{
	if (current_size_task == 0 || taskID >= current_size_task) return;
	uint32_t add_delay = SCH_tasks_G[taskID].Delay;
	for (int i = taskID; i < current_size_task - 1; i++)
	SCH_tasks_G[i] = SCH_tasks_G[i + 1];
	SCH_tasks_G[current_size_task - 1].pTask = 0x0000;
	SCH_tasks_G[current_size_task - 1].Delay = 0;
	SCH_tasks_G[current_size_task - 1].Period = 0;
	SCH_tasks_G[current_size_task - 1].Runme = 0;
	SCH_tasks_G[current_size_task - 1].TaskID = 0;
	if (taskID != current_size_task - 1) SCH_tasks_G[taskID].Delay += add_delay;

	current_size_task--;
}
