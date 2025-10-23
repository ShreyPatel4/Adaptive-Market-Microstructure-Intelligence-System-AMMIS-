add_executable(latency_smoke
  latency_smoke.cpp
)

target_link_libraries(latency_smoke
  PRIVATE
    ammis_core
    benchmark::benchmark
    benchmark::benchmark_main
)

ammis_set_project_warnings(latency_smoke)
ammis_configure_pgo(latency_smoke)
