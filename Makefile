CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic -O2 -Iinclude

CORE_SRCS := src/record.cpp src/validation.cpp src/doubly_list.cpp
CORE_OBJS := $(CORE_SRCS:.cpp=.o)

TEST_BIN  := tests/test_runner

.PHONY: all build test bench clean

all: build

build:
	@echo "Full app binary will be added in Phase 4."

test: $(TEST_BIN)
	./$(TEST_BIN)

$(TEST_BIN): $(CORE_OBJS) tests/test_main.o
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

bench:
	@echo "Benchmarks will be added in Phase 5."

clean:
	rm -f $(CORE_OBJS) tests/test_main.o $(TEST_BIN)
