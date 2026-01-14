#ifndef __CONDITION_H__
#define __CONDITION_H__

#include "NonCopyable.h"
#include <pthread.h>

class MutexLock; //前向声明，防止头文件互相包含,只要不是生成对象，更多用前向声明

class Condition
: NonCopyable
{
public:
	Condition(MutexLock &mutex);
	~Condition();
	void wait();
	void notify();
	void notifyAll();
private:
	pthread_cond_t _cond;
	MutexLock &_mutex;
};

#endif
