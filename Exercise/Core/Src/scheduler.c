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
	if (current_size_task == 0) // truong mang rong
	{
		SCH_tasks_G[0].pTask = pFunction;
		SCH_tasks_G[0].Delay = adjustedDelay;
		SCH_tasks_G[0].Period = PERIOD / TICK;
		SCH_tasks_G[0].Runme = 0;
		SCH_tasks_G[0].TaskID = 0;
	}
	else
	{
		int indexTmport = 0;
		int i = 0;
		while (i <= current_size_task - 1 && i >= 0)
		{
			if (adjustedDelay >= SCH_tasks_G[i].Delay)
			{
				adjustedDelay -= SCH_tasks_G[i].Delay;
				indexTmport++;
				i++;
			}
			else i = -1;
		}
		for (int i = current_size_task - 1; i >= indexTmport; i--)
		{
			SCH_tasks_G[i].Delay -= adjustedDelay;
			SCH_tasks_G[i + 1] = SCH_tasks_G[i];
			SCH_tasks_G[i + 1].TaskID++;
		}
		SCH_tasks_G[indexTmport].pTask = pFunction;
		SCH_tasks_G[indexTmport].Delay = adjustedDelay;
		SCH_tasks_G[indexTmport].Period = PERIOD / TICK;
		SCH_tasks_G[indexTmport].Runme = 0;
		SCH_tasks_G[indexTmport].TaskID = 0;
	}
	current_size_task++;




/*
	if(current_size_task == SCH_MAX_TASKS) return;
	if (current_size_task == 0) // truong mang rong
	{
		SCH_tasks_G[0].pTask = pFunction;
		SCH_tasks_G[0].Delay = DELAY / TICK;
		SCH_tasks_G[0].Period = PERIOD / TICK;
		SCH_tasks_G[0].Runme = 0;
		SCH_tasks_G[0].TaskID = 0;
	}
	else
	{
		if (DELAY < SCH_tasks_G[0].Delay) // truong hop them vao vi tri dau
		{
			for (uint8_t i = current_size_task - 1; i > 0; i--)
			{
				SCH_tasks_G[i].Delay -= delay_update;
				SCH_tasks_G[i + 1] = SCH_tasks_G[i];
				SCH_tasks_G[i + 1].TaskID++;
			}
			SCH_tasks_G[1] = SCH_tasks_G[0];
			SCH_tasks_G[1].TaskID = 1;
			SCH_tasks_G[0].pTask = pFunction;
			SCH_tasks_G[0].Delay = DELAY / TICK;
			SCH_tasks_G[0].Period = PERIOD / TICK;
			SCH_tasks_G[0].Runme = 0;
			SCH_tasks_G[0].TaskID = 0;
			delay_update = 0;
		}
		else
		{
			uint8_t idx = current_size_task - 1;
			while (idx > 0 && DELAY < SCH_tasks_G[idx].Delay)
			{
				SCH_tasks_G[idx + 1] = SCH_tasks_G[idx];
				SCH_tasks_G[idx + 1].TaskID = idx + 1;
				idx--;



				if (DELAY < SCH_tasks_G[idx].Delay)
				{
					SCH_tasks_G[idx + 1] = SCH_tasks_G[idx];
					SCH_tasks_G[idx + 1].TaskID = idx + 1;
					idx--;
				}
				else idx = current_size_task;




			}
			SCH_tasks_G[idx + 1].pTask = pFunction;
			SCH_tasks_G[idx + 1].Delay = DELAY / TICK;
			SCH_tasks_G[idx + 1].Period = PERIOD / TICK;
			SCH_tasks_G[idx + 1].Runme = 0;
			SCH_tasks_G[idx + 1].TaskID = idx + 1;
		}
	}
	current_size_task++;*/
}

void SCH_Update(void) // timerRun
{
	if (current_size_task > 0)
	{
		if(SCH_tasks_G[0].Delay > 0)
		{
			SCH_tasks_G[0].Delay--;
			//delay_update++;
		}
		else
		SCH_tasks_G[0].Runme += 1;
	}
}

void SCH_Dispatch_Tasks(void) // check flag
{
	if (current_size_task == 0) return;

	if (SCH_tasks_G[0].Runme > 0)
	{
		for (int i = 1; i < current_size_task; i++)
		if (SCH_tasks_G[i].Delay == 0) SCH_tasks_G[i].Runme++;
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



	/*if (SCH_tasks_G[0].Runme > 0)
	{
		for (int i = 1; i < current_size_task; i++)
		{
			SCH_tasks_G[i].Delay -= delay_update;
			if (SCH_tasks_G[i].Delay <= 0) SCH_tasks_G[i].Runme++;
		}
		delay_update = 0;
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
	}*/
}

void SCH_Delete_Task(uint32_t taskID)
{
	if (current_size_task == 0 || taskID > current_size_task - 1) return;
	uint32_t add_delay = SCH_tasks_G[taskID].Delay;
	if(taskID < current_size_task - 1)
	{
		for (int i = taskID; i < current_size_task - 1; i++)
		{
			SCH_tasks_G[i].pTask = SCH_tasks_G[i + 1].pTask;
			SCH_tasks_G[i].Delay = SCH_tasks_G[i + 1].Delay + add_delay;
			SCH_tasks_G[i].Period = SCH_tasks_G[i + 1].Period;
			SCH_tasks_G[i].Runme = SCH_tasks_G[i + 1].Runme;
		}
	}
	SCH_tasks_G[current_size_task - 1].pTask = 0x0000;
	SCH_tasks_G[current_size_task - 1].Delay = 0;
	SCH_tasks_G[current_size_task - 1].Period = 0;
	SCH_tasks_G[current_size_task - 1].Runme = 0;
	SCH_tasks_G[current_size_task - 1].TaskID = 0;
	current_size_task--;
}
