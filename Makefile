CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic -O2
LIB_NAME := logger

BUILD_DIR := build
OBJ_DIR := $(BUILD_DIR)/obj

LIB_INCLUDE := logger/include
LIB_SRC := $(wildcard logger/src/*.cpp)
LIB_OBJ := $(patsubst logger/src/%.cpp,$(OBJ_DIR)/%.o,$(LIB_SRC))

APP_SRC := $(wildcard app/src/*.cpp)
APP := $(BUILD_DIR)/logger_app

TEST_SRC := $(wildcard tests/test_*.cpp)
TEST_BIN := $(patsubst tests/%.cpp,$(BUILD_DIR)/%,$(TEST_SRC))

UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S),Darwin)
    LIB := $(BUILD_DIR)/lib$(LIB_NAME).dylib
    SHARED_FLAGS := -dynamiclib -install_name @rpath/lib$(LIB_NAME).dylib
    RPATH := -Wl,-rpath,@loader_path
else
    LIB := $(BUILD_DIR)/lib$(LIB_NAME).so
    SHARED_FLAGS := -shared -Wl,-soname,lib$(LIB_NAME).so
    RPATH := -Wl,-rpath,'$$ORIGIN'
endif

APP_LDFLAGS := -L$(BUILD_DIR) -l$(LIB_NAME) -pthread $(RPATH)

.PHONY: all lib app test clean

all: lib app

lib: $(LIB)

app: $(APP)

$(LIB): $(LIB_OBJ)
	@mkdir -p $(dir $@)
	$(CXX) $(SHARED_FLAGS) -o $@ $^

$(OBJ_DIR)/%.o: logger/src/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -fPIC -I$(LIB_INCLUDE) -c $< -o $@

$(APP): $(APP_SRC) $(LIB)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -I$(LIB_INCLUDE) -Iapp/src $(APP_SRC) -o $@ $(APP_LDFLAGS)

test: $(TEST_BIN)
	@status=0; \
	for t in $(TEST_BIN); do \
		printf '== %s ==\n' "$$t"; \
		"$$t" || status=1; \
	done; \
	exit $$status

$(BUILD_DIR)/%: tests/%.cpp $(LIB)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -I$(LIB_INCLUDE) -Iapp/src -Itests $< -o $@ $(APP_LDFLAGS)

clean:
	rm -rf $(BUILD_DIR)
