#pragma once
#include <cstdint>
#include <string>


//static void report_error(const int line, const std::string& where, const std::string& message, PloxState& state)
//{
//	std::cerr << "[line " << line << "] Error" << where << ": " << message;
//	state.had_error = true;
//}
//
//static void error(const int line, const std::string& message)
//{
//	report(line, "", message);
//}

namespace plox
{
	// need to use exceptions for runtime errors
	struct Diagnostic
	{
		std::uint32_t line;
		std::string message;
	};

	static auto report_diagnostic(const Diagnostic& diagnostic) -> std::string
	{
		return "Line: " + std::to_string(diagnostic.line) + "\nMessage: " + diagnostic.message;
	}
}
