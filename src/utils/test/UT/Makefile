.PHONY: all build test clean coverage help

BUILD_DIR = build
SOURCE_DIR ?= ../../logger.cpp

all: build test

help:
	@echo "UT Project Build System"
	@echo ""
	@echo "Available targets:"
	@echo "  all      - Build and run tests (default)"
	@echo "  build    - Build the test executable"
	@echo "  test     - Run unit tests"
	@echo "  coverage - Generate coverage report"
	@echo "  clean    - Clean build artifacts"
	@echo ""
	@echo "Variables:"
	@echo "  SOURCE_DIR - Path to source code (default: ../../logger.cpp)"

build:
	@mkdir -p $(BUILD_DIR)
	@cd $(BUILD_DIR) && conan install .. --build=missing 2>/dev/null || true
	@cd $(BUILD_DIR) && cmake .. -DSOURCE_DIR=$(abspath $(SOURCE_DIR))
	@cd $(BUILD_DIR) && make -j$$(nproc)

test: build
	@echo "Running unit tests..."
	@cd $(BUILD_DIR) && ./ut_runner --gtest_color=yes

coverage: test
	@echo "Generating coverage report..."
	@cd $(BUILD_DIR) && gcov -r CMakeFiles/ut_runner.dir/unittest/*.gcno 2>/dev/null || true
	@lcov --capture --directory $(BUILD_DIR) --output-file $(BUILD_DIR)/coverage.info 2>/dev/null || true
	@lcov --remove $(BUILD_DIR)/coverage.info '/usr/*' --output-file $(BUILD_DIR)/coverage.info 2>/dev/null || true
	@genhtml $(BUILD_DIR)/coverage.info --output-directory $(BUILD_DIR)/coverage_report 2>/dev/null || true
	@echo ""
	@echo "Coverage report generated: $(BUILD_DIR)/coverage_report/index.html"

clean:
	@rm -rf $(BUILD_DIR)
	@rm -f *.gcov *.gcda *.gcno
	@echo "Build artifacts cleaned"
