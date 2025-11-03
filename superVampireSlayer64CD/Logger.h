#pragma once
#include <fstream>

class Logger
{
private:

	std::ofstream m_fileOut = std::ofstream("log.txt");

	Logger() {}

	static Logger & getInstance()	// Becomes private
	{
		static Logger instance;
		return instance;
	}

	void logImplementation(const std::string & a_str)	// Becomes private
	{
		m_fileOut << a_str << "\n";
	}

public:

	static void log(const std::string & a_str)
	{
		getInstance().logImplementation(a_str);
	}
};

// Ouside usage:
// Logger::log("Hello");

