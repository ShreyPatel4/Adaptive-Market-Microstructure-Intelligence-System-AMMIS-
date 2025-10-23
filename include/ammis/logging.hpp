#pragma once

#include <memory>
#include <spdlog/logger.h>

namespace ammis {

std::shared_ptr<spdlog::logger> init_logging();
std::shared_ptr<spdlog::logger> get_logger();

} // namespace ammis
