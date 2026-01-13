#include "TaskQueue.h"

TaskQueue::TaskQueue(size_t sz)
: _queSize(sz)
, _que()
, _mutex()
, _notEmpty(_mutex)
, _notFull(_mutex)
{

}

TaskQueue::~TaskQueue()
{

}

bool TaskQueue::empty()const
{
	return 0 == _que.size();
}

bool TaskQueue::full() const
{
	return _que.size() == _queSize;
}

void TaskQueue::push(const int &value)
{
	//先上锁
	_mutex.lock();
	//不用if，用while是防止虚假唤醒
	while(full())
	{
		//等待notFull，将该线程加入等待队列
		_notFull.wait();
	}

	_que.push(value);
	//通知notEmpty的线程
	_notEmpty.notify();
	_mutex.unlock();
}

int TaskQueue::pop()
{
	// 为了让锁自动销毁，使用RAII的思想,封装
	// MutexLockGuard,栈退出自动执行析构函数
	// _mutex.lock();
	MutexLockGuard autoLock(_mutex);
	//防止虚假唤醒（如empty时，有两个生产者
	//产生竞态条件），if要换成while
	while(empty())
	{
		_notEmpty.wait();
	}
	int tmp = _que.front();

	_que.pop();
	_notFull.notify();
	// _mutex.unlock();
	return tmp;
}




