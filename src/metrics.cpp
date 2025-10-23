#include "ammis/metrics.hpp"

#include <mutex>
#include <prometheus/counter_builder.h>

namespace ammis {

namespace {
std::once_flag init_flag;
MetricsContext context;

void setup_metrics() {
  context.exposer = std::make_shared<prometheus::Exposer>("0.0.0.0:9464");
  context.registry = std::make_shared<prometheus::Registry>();
  context.exposer->RegisterCollectable(context.registry);

  auto &counter_family = prometheus::BuildCounter()
                             .Name("ammis_startup_total")
                             .Help("Number of times the AMMIS application has started")
                             .Register(*context.registry);
  context.startup_counter = &counter_family.Add({});
}
} // namespace

MetricsContext &init_metrics() {
  std::call_once(init_flag, setup_metrics);
  return context;
}

MetricsContext &get_metrics() {
  return init_metrics();
}

} // namespace ammis
