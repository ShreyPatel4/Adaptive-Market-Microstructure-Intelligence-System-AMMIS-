#pragma once

#include <memory>
#include <prometheus/counter.h>
#include <prometheus/exposer.h>
#include <prometheus/registry.h>

namespace ammis {

struct MetricsContext {
  std::shared_ptr<prometheus::Exposer> exposer;
  std::shared_ptr<prometheus::Registry> registry;
  prometheus::Counter *startup_counter{nullptr};
};

MetricsContext &init_metrics();
MetricsContext &get_metrics();

} // namespace ammis
