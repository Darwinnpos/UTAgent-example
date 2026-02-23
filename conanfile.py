from conan import ConanFile
from conan.tools.cmake import CMake, cmake_layout


class ExampleProjectConan(ConanFile):
    name = "example_project"
    version = "1.0"
    settings = "os", "compiler", "build_type", "arch"
    generators = "CMakeDeps", "CMakeToolchain"

    def requirements(self):
        self.requires("gtest/1.14.0")
        self.requires("boost/1.83.0")

    def layout(self):
        cmake_layout(self)

    def build(self):
        cmake = CMake(self)
        cmake.configure()
        cmake.build()
