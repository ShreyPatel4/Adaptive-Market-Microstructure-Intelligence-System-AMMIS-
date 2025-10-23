#include <benchmark/benchmark.h>
#include <numeric>
#include <queue>
#include <vector>

namespace {

constexpr std::size_t kSampleSize = 1024;

void QueueRoundTrip(benchmark::State &state) {
  std::queue<int> queue;
  std::vector<int> payload(kSampleSize);
  std::iota(payload.begin(), payload.end(), 0);

  for (auto _ : state) {
    for (auto value : payload) {
      queue.push(value);
    }

    while (!queue.empty()) {
      benchmark::DoNotOptimize(queue.front());
      queue.pop();
    }
  }

  state.counters["items_per_second"] = benchmark::Counter(
      static_cast<double>(kSampleSize) * state.iterations(), benchmark::Counter::kIsRate);
}

} // namespace

BENCHMARK(QueueRoundTrip);

BENCHMARK_MAIN();
