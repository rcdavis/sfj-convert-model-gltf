#include "Utils/Log.h"

#include <array>

#include "spdlog/spdlog.h"
#include "spdlog/sinks/stdout_color_sinks.h"
#include "spdlog/sinks/basic_file_sink.h"

std::shared_ptr<spdlog::logger> Log::s_CoreLogger;

void Log::Init() {
	std::array<spdlog::sink_ptr, 2> logSinks {
		std::make_shared<spdlog::sinks::stderr_color_sink_mt>(),
		std::make_shared<spdlog::sinks::basic_file_sink_mt>("SFJ.log", true)
	};

	logSinks[0]->set_pattern("%^[%T] %n: %v%$");
	logSinks[1]->set_pattern("[%T] [%l] %n: %v");

	s_CoreLogger = std::make_shared<spdlog::logger>("SFJ", std::cbegin(logSinks), std::cend(logSinks));
	s_CoreLogger->set_level(spdlog::level::trace);
	s_CoreLogger->flush_on(spdlog::level::trace);
	spdlog::register_logger(s_CoreLogger);
}
