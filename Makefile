CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic -O2 -Iinclude

CORE_SRCS := src/record.cpp src/validation.cpp src/doubly_list.cpp src/singly_list.cpp src/manager.cpp
CORE_OBJS := $(CORE_SRCS:.cpp=.o)

APP_BIN   := maintenance_app
TEST_BIN  := tests/test_runner
BENCH_BIN := bench/bench_runner

.PHONY: all build test bench clean

all: build

build: $(APP_BIN)

$(APP_BIN): $(CORE_OBJS) src/main.o
	$(CXX) $(CXXFLAGS) -o $@ $^

test: $(TEST_BIN)
	./$(TEST_BIN)

$(TEST_BIN): $(CORE_OBJS) tests/test_main.o
	$(CXX) $(CXXFLAGS) -o $@ $^

bench: $(BENCH_BIN)
	./$(BENCH_BIN)

$(BENCH_BIN): $(CORE_OBJS) bench/bench_main.o
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

clean:
	rm -f $(CORE_OBJS) src/main.o tests/test_main.o bench/bench_main.o $(APP_BIN) $(TEST_BIN) $(BENCH_BIN)
