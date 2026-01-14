#ifndef __MUTEXLOCK_H__
#define __MUTEXLOCK_H__

#include "NonCopyable.h"
#include <pthread.h>

class MutexLock
: NonCopyable
{
public:
	MutexLock();
	~MutexLock();
	void lock();
	void unlock();
	pthread_mutex_t*getMutexLockPtr()
	{
		return &_mutex;
	}
	
	//对象语义禁止赋值和拷贝,因为对象讲究资源的独占
	//
	// MutexLock(const MutexLock &lhs) = delete;
	// MutexLock &operator=(const MutexLock &rhs) = delete;

private:
	pthread_mutex_t _mutex;

};

class MutexLockGuard
{
public:
	MutexLockGuard(MutexLock &mutex)
		: _mutex(mutex)
	{
		_mutex.lock();
	}

	~MutexLockGuard()
	{
		_mutex.unlock();
	}

private:
	MutexLock &_mutex;
};

#endif

