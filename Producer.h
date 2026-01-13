#ifndef __PRODUCER_H__
#define __PRODUCER_H__

#include "Thread.h"
#include "TaskQueue.h"
#include <stdlib.h>

class Producer
: public Thread
{
public:
	Producer(TaskQueue& taskque)
	: _taskQue(taskque)
	{

	}


	~Producer()
	{
	}

	void run() override
	{

	}
private:
	TaskQueue &_taskQue;
};

#endif
