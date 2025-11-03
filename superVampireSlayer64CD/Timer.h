#pragma once

#include <chrono>

class Timer
{
private:

	long long m_start = 0, m_end = 0;
	std::chrono::time_point<std::chrono::high_resolution_clock> m_startTimePoint;

public:

	Timer()
	{
		start();
	}

	void start()
	{
		m_startTimePoint = std::chrono::high_resolution_clock::now();
	}

	long long elapsed()
	{
		using namespace std::chrono;
		auto endTimePoint = high_resolution_clock::now();
		m_start = time_point_cast<microseconds>(m_startTimePoint).time_since_epoch().count();
		m_end = time_point_cast<microseconds>(endTimePoint).time_since_epoch().count();

		return m_end - m_start;
	}
};

