#include "Thread.h"
#include <stdio.h>

//注册回调函数
Thread::Thread()
: _thid(0)
, _isRunning(false)
{

}

Thread::~Thread()
{
	if(_isRunning)
	{
		//子线程与主线程分离，子线程自己回收资源
		pthread_detach(_thid);
	}
}

void Thread::start()
{
	//threadFunc要设置为静态函数，因为pthread_create第三个参数
	//是函数指针，该指针类型已经被固定，如果将threadFunc设计为
	//成员函数，会多出this
	int ret = pthread_create(&_thid, nullptr, threadFunc, this);
	if(ret)
	{
		perror("pthread_create");
		return;
	}

	_isRunning = true;
}

void Thread::join()
{
	if(_isRunning)
	{
		int ret = pthread_join(_thid, nullptr);
		if(ret)
		{
			perror("pthread_join");
			return;
		}

		_isRunning = false;
	}
}

void *Thread::threadFunc(void *arg)
{
	//传入this
	Thread *pth = static_cast<Thread*>(arg);
	if(pth)
	{
		pth->run();
	}
	pthread_exit(nullptr);
}
