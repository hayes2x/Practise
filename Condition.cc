#include "Condition.h"
#include "MutexLock.h"
#include <stdio.h>

Condition::Condition(MutexLock &mutex)
	: _mutex(mutex)
	  //引用参数必须在初始化列表里初始化，不能
	  //在构造函数里初始化
{
	int ret = pthread_cond_init(& _cond, nullptr);
	if(ret)
	{
		perror("pthread_cond_init");
	}
}

Condition::~Condition()
{
	int ret = pthread_cond_destroy(& _cond);
	if(ret)
	{
		perror("pthread_cond_destroy");
	}
}
void Condition::wait()
{
	pthread_cond_wait(&_cond, _mutex.getMutexLockPtr());
}
void Condition::notify()
{
	//signal至少唤醒一个
	int ret = pthread_cond_signal(&_cond);
	if(ret)
	{
		perror("pthread_cond_signal");
	}
}
void Condition::notifyAll()
{
	int ret = pthread_cond_broadcast(&_cond);
	if(ret)
	{
		perror("pthread_cond_broadcast");
	}
}
