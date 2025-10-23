add_library(ammis_core
  logging.cpp
  metrics.cpp
)

target_include_directories(ammis_core PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../include>
  $<INSTALL_INTERFACE:include>
)

target_link_libraries(ammis_core
  PUBLIC
    spdlog::spdlog
    prometheus-cpp::core
    prometheus-cpp::pull
)

ammis_set_project_warnings(ammis_core)
ammis_configure_pgo(ammis_core)

add_executable(ammis_app
  main.cpp
)

target_link_libraries(ammis_app
  PRIVATE
    ammis_core
)

ammis_set_project_warnings(ammis_app)
ammis_configure_pgo(ammis_app)
