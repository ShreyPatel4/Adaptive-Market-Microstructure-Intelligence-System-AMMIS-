#include "ammis/logging.hpp"

#include <mutex>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/spdlog.h>

namespace ammis {

namespace {
std::once_flag init_flag;
std::shared_ptr<spdlog::logger> logger;

void setup_logger() {
  auto console_sink = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
  console_sink->set_pattern("[%Y-%m-%d %H:%M:%S.%f] [%^%l%$] %v");
  logger = std::make_shared<spdlog::logger>("ammis", console_sink);
  spdlog::register_logger(logger);
  spdlog::set_default_logger(logger);
  spdlog::set_level(spdlog::level::info);
}
} // namespace

std::shared_ptr<spdlog::logger> init_logging() {
  std::call_once(init_flag, setup_logger);
  return logger;
}

std::shared_ptr<spdlog::logger> get_logger() {
  return init_logging();
}

} // namespace ammis
