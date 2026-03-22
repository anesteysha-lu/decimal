CC := gcc
AR := ar
ARFLAGS := rcs
PKG_CONFIG ?= pkg-config

PROJECT := s21_decimal
LIB_NAME := $(PROJECT).a

SRC_DIR := .
TEST_DIR := ./tests
SCRIPT_DIR := ./scripts
BUILD_DIR ?= build
OBJ_DIR := $(BUILD_DIR)/obj
TEST_OBJ_DIR := $(BUILD_DIR)/test
REPORT_DIR := $(BUILD_DIR)/report
SRC_ROOT := $(CURDIR)
GENHTML_DIR := $(REPORT_DIR)/lcov

CSTD := -std=c11
WARN := -Wall -Wextra -Werror
BASE_CFLAGS := $(CSTD) $(WARN)
CFLAGS ?= $(BASE_CFLAGS)
CPPFLAGS := -I$(SRC_DIR) -I$(TEST_DIR)

CHECK_CFLAGS := $(shell $(PKG_CONFIG) --cflags check 2>/dev/null)
CHECK_LIBS := $(shell $(PKG_CONFIG) --libs check 2>/dev/null)
CLANG_FORMAT := clang-format

SRC_FILES := $(wildcard $(SRC_DIR)/*.c)
TEST_FILES := $(wildcard $(TEST_DIR)/*.c)
HEADER_FILES := $(wildcard $(SRC_DIR)/*.h)
TEST_HEADER_FILES := $(wildcard $(TEST_DIR)/*.h) $(wildcard $(TEST_DIR)/legacy/*.h)
FORMAT_FILES := $(SRC_FILES) $(HEADER_FILES) $(TEST_FILES) $(TEST_HEADER_FILES)

SRC_OBJS := $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SRC_FILES))
TEST_OBJS := $(patsubst $(TEST_DIR)/%.c,$(TEST_OBJ_DIR)/%.o,$(TEST_FILES))

TEST_BIN := $(BUILD_DIR)/$(PROJECT)_tests
GCOV_BUILD_DIR := $(BUILD_DIR)/gcov
GCOV_INFO := $(GCOV_BUILD_DIR)/coverage.info
GCOV_FILTERED_INFO := $(GCOV_BUILD_DIR)/coverage.filtered.info
COVERAGE_SUMMARY := $(REPORT_DIR)/index.html
COVERAGE_HTML := $(GENHTML_DIR)/index.html
SUMMARY_SCRIPT := $(SCRIPT_DIR)/render_coverage_summary.sh

UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S),Darwin)
  OPEN_CMD := open
else
  OPEN_CMD := xdg-open
endif

ifeq ($(COVERAGE),1)
  CFLAGS += --coverage
  LDFLAGS += --coverage
endif

all: $(LIB_NAME)

$(LIB_NAME): $(SRC_OBJS)
	$(AR) $(ARFLAGS) $@ $^

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c $(SRC_DIR)/s21_decimal.h
	mkdir -p $(@D)
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

$(TEST_OBJ_DIR)/%.o: $(TEST_DIR)/%.c $(TEST_DIR)/test.h $(SRC_DIR)/s21_decimal.h
	mkdir -p $(@D)
	$(CC) $(CFLAGS) $(CPPFLAGS) $(CHECK_CFLAGS) -c $< -o $@

$(TEST_BIN): $(SRC_OBJS) $(TEST_OBJS)
	mkdir -p $(@D)
	$(CC) $(CFLAGS) $(SRC_OBJS) $(TEST_OBJS) $(CHECK_LIBS) $(LDFLAGS) -o $@

check_deps:
	@$(PKG_CONFIG) --exists check || { \
		printf "Error: package 'check' not found. Install it or set PKG_CONFIG_PATH.\n"; \
		exit 1; \
	}

test: check_deps $(TEST_BIN)
	./$(TEST_BIN)

style:
	$(CLANG_FORMAT) -n $(FORMAT_FILES)

format:
	$(CLANG_FORMAT) -i $(FORMAT_FILES)

clang: format

gcov_report: check_deps
	$(MAKE) clean
	$(MAKE) COVERAGE=1 BUILD_DIR=$(GCOV_BUILD_DIR) test
	lcov --capture --directory $(GCOV_BUILD_DIR) --base-directory $(SRC_ROOT) --output-file $(GCOV_INFO)
	lcov --ignore-errors unused --remove $(GCOV_INFO) \
		"$(SRC_ROOT)/tests/*" "$(SRC_ROOT)/tests/legacy/*" \
		"$(SRC_ROOT)/tests/archive/*" \
		"$(SRC_ROOT)/s21_decimal_helpers.c" "/Library/*" \
		"/Applications/Xcode.app/*" "/usr/include/*" \
		--output-file $(GCOV_FILTERED_INFO)
	genhtml $(GCOV_FILTERED_INFO) --output-directory $(GENHTML_DIR)
	@if [ -x "$(SUMMARY_SCRIPT)" ]; then \
		$(SUMMARY_SCRIPT) $(GCOV_FILTERED_INFO) $(COVERAGE_SUMMARY) lcov; \
		printf "HTML report: %s\n" "$(abspath $(COVERAGE_SUMMARY))"; \
		if command -v $(OPEN_CMD) >/dev/null 2>&1; then $(OPEN_CMD) $(COVERAGE_SUMMARY) >/dev/null 2>&1 || true; fi; \
	else \
		printf "HTML report: %s\n" "$(abspath $(COVERAGE_HTML))"; \
		if command -v $(OPEN_CMD) >/dev/null 2>&1; then $(OPEN_CMD) $(COVERAGE_HTML) >/dev/null 2>&1 || true; fi; \
	fi

clean:
	rm -rf $(BUILD_DIR) $(LIB_NAME)

.PHONY: all clean check_deps test style format clang gcov_report
