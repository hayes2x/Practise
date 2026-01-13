#include <iostream>

class Singleton 
{
private:
	Singleton()
	{

	}

	Singleton(const Singleton&)= delete;
	Singleton& operator=(const Singleton&)=delete;
public:
	static Singleton& getInstance()
	{
		static Singleton sglton;
		return sglton;
	}

};

class singleton
{
private:
	singleton()
	{

	}

	singleton(const singleton& sgt) = delete;
	singleton& operator=(const singleton&) = delete;
public:
	static singleton& getInstance()
	{
		static singleton sgt;
		return sgt;
	}
};

