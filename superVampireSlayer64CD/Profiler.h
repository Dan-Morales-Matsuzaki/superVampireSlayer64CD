#pragma once
#include <fstream>
#include <mutex>
#include <algorithm>
#include <chrono>

struct ProfileResult
{
	const std::string name	= "Default";
	long long start			= 0;
	long long end			= 0;
	size_t threadID			= 0;
};

class Profiler
{
private:

	std::string m_outputFile = "results.json";
	size_t m_profileCount = 0;
	std::ofstream m_outputStream;
	std::mutex m_lock;

	Profiler()
	{
		m_outputStream = std::ofstream(m_outputFile);
		writeHeader();
	}	

	void writeHeader() { m_outputStream << "{\"otherData\": {},\"traceEvents\":["; }
	void writeFooter() { m_outputStream << "]}"; }

public:

	static Profiler & getInstance()
	{
		static Profiler instance;
		return instance;
	}

	~Profiler()
	{
		writeFooter();
	}

	void writeProfile(const ProfileResult & a_result)
	{
		std::lock_guard<std::mutex> lock(m_lock); 

		if (m_profileCount++ > 0) { m_outputStream << ","; }


		std::string name = a_result.name;
		std::replace(name.begin(), name.end(), '"', '\'');

		m_outputStream << "\n{";
		m_outputStream << "\"cat\":\"function\",";
		m_outputStream << "\"dur\":" << (a_result.end - a_result.start) << ',';
		m_outputStream << "\"name\":\"" << name << "\",";
		m_outputStream << "\"ph\":\"X\",";
		m_outputStream << "\"pid\":0,";
		m_outputStream << "\"tid\":" << a_result.threadID << ",";
		m_outputStream << "\"ts\":" << a_result.start;
		m_outputStream << "}";
			
	}
	
};



#define PROFILING 1
#ifdef PROFILING
	#define PROFILE_SCOPE(name) \
			ProfileTimer timer##__LINE__(name)
	#define PROFILE_FUNCTION() \
			PROFILE_SCOPE(__FUNCTION__)
#else
	#define PROFILE_SCOPE(name)
	#define PROFILE_FUNCTION()
#endif

class ProfileTimer
{
private:

	typedef std::chrono::time_point<std::chrono::high_resolution_clock> ClockType;

	ClockType		m_startTimePoint;
	ProfileResult	m_result;
	bool			m_stopped = false;

public:

	ProfileTimer(const std::string& a_strName)
		: m_result({ a_strName, 0, 0, 0 })
	{
		start();
	}

	~ProfileTimer()
	{
		stop();
	}

	void start()
	{
		// A static varibale to store the last start time recorded
		static long long lastStartTime = 0;

		// Grab the actual start time using std::chrono
		using namespace std::chrono;
		m_startTimePoint = high_resolution_clock::now();
		m_result.start = time_point_cast<microseconds>(m_startTimePoint).time_since_epoch().count();

		// If it's the same as the previous start time, add 1 to it
		// (to solve a display issue bug in chrome://tracing)
		m_result.start += (m_result.start == lastStartTime ? 1 : 0);

		// Record the fixed time as the previous start time
		lastStartTime = m_result.start;

		m_stopped = false;
	}

	void stop()
	{
		if (m_stopped)
		{
			return;
		}

		using namespace std::chrono;
		auto endTimePoint = high_resolution_clock::now();
		m_result.end = time_point_cast<microseconds>(endTimePoint).time_since_epoch().count();
		m_result.threadID = std::hash<std::thread::id>{}(std::this_thread::get_id());

		Profiler::getInstance().writeProfile(m_result);

		m_stopped = true;
	}
};
