from conan import ConanFile
from conan.tools.cmake import CMake, cmake_layout


class AmmisConan(ConanFile):
    name = "ammis"
    version = "0.1.0"
    package_type = "application"
    settings = "os", "compiler", "build_type", "arch"
    generators = ("CMakeDeps", "CMakeToolchain")
    requires = (
        "spdlog/1.12.0",
        "prometheus-cpp/1.1.0",
        "gtest/1.14.0",
        "benchmark/1.8.3",
    )
    tool_requires = ("cmake/3.27.7", "ninja/1.11.1")
    default_options = {
        "spdlog:header_only": False,
        "prometheus-cpp:with_pull": True,
        "prometheus-cpp:with_push": False,
        "prometheus-cpp:with_compression": False,
    }

    def layout(self):
        cmake_layout(self)

    def configure(self):
        if self.settings.get_safe("compiler") == "msvc":
            self.options["spdlog"].shared = True

    def build(self):
        cmake = CMake(self)
        cmake.configure()
        cmake.build()

    def package(self):
        pass

    def package_info(self):
        self.cpp_info.libs = []
