#include "ammis/logging.hpp"
#include "ammis/metrics.hpp"

#include <chrono>
#include <thread>

int main() {
  auto logger = ammis::init_logging();
  auto &metrics = ammis::init_metrics();
  if (metrics.startup_counter != nullptr) {
    metrics.startup_counter->Increment();
  }

  logger->info("AMMIS bootstrap complete. Metrics available on http://localhost:9464/metrics");
  logger->info("Allowing metrics server to warm up for 5 seconds before exit...");
  std::this_thread::sleep_for(std::chrono::seconds(5));
  logger->info("Shutdown complete.");
  return 0;
}
