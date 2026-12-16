#include "Utils/Log.h"

#include <array>

#include "spdlog/spdlog.h"
#include "spdlog/sinks/stdout_color_sinks.h"
#include "spdlog/sinks/basic_file_sink.h"

std::shared_ptr<spdlog::logger> Log::s_CoreLogger;

void Log::Init(const std::string& tag, const Level level) {
#ifdef LOGGING_ENABLED
	spdlog::level::level_enum spdlogLevel = spdlog::level::trace;
	switch (level) {
		case Level::Info:
			spdlogLevel = spdlog::level::info;
			break;
		case Level::Warn:
			spdlogLevel = spdlog::level::warn;
			break;
		case Level::Error:
			spdlogLevel = spdlog::level::err;
			break;
		case Level::Critical:
			spdlogLevel = spdlog::level::critical;
			break;
		case Level::Off:
			spdlogLevel = spdlog::level::off;
			break;
		default:
			break;
	}

	std::array<spdlog::sink_ptr, 2> logSinks {
		std::make_shared<spdlog::sinks::stderr_color_sink_mt>(),
		std::make_shared<spdlog::sinks::basic_file_sink_mt>(tag + ".log", true)
	};

	logSinks[0]->set_pattern("%^[%T] %n: %v%$");
	logSinks[1]->set_pattern("[%T] [%l] %n: %v");

	s_CoreLogger = std::make_shared<spdlog::logger>(tag, std::cbegin(logSinks), std::cend(logSinks));
	s_CoreLogger->set_level(spdlogLevel);
	s_CoreLogger->flush_on(spdlogLevel);
	spdlog::register_logger(s_CoreLogger);
#endif
}
