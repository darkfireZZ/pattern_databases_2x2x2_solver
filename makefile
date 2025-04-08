
CC := cc
BUILD := build
BUILD_OBJ := $(BUILD)/obj
BUILD_TEST_OBJ := $(BUILD)/obj/test
BUILD_EXE_OBJ := $(BUILD)/obj/exe
SRC := src
TEST_SRC := src/test
EXE_SRC := src/exe
SRC_FILES := $(wildcard $(SRC)/*.c)
OBJ_FILES := $(patsubst $(SRC)/%.c, $(BUILD_OBJ)/%.o, $(SRC_FILES))
TEST_SRC_FILES := $(wildcard $(TEST_SRC)/*.c)
TEST_OBJ_FILES := $(patsubst $(TEST_SRC)/%.c, $(BUILD_TEST_OBJ)/%.o, $(TEST_SRC_FILES))

CFLAGS := -std=c99 -Werror -O3

include cflax.mk
CFLAGS += $(CFLAX)

ifdef PATTERN_DATABASE
	CFLAGS += -DPATTERN_DATABASE
endif

all: build
	echo "$(CFLAGS)"

build: $(BUILD)/bench $(BUILD)/test

bench: $(BUILD)/bench
	$<

test: $(BUILD)/test
	$<

$(BUILD)/bench: $(OBJ_FILES) $(BUILD_EXE_OBJ)/bench.o
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD)/test: $(OBJ_FILES) $(TEST_OBJ_FILES) $(BUILD_EXE_OBJ)/test.o
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD_OBJ)/%.o: $(SRC)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_TEST_OBJ)/%.o: $(TEST_SRC)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_EXE_OBJ)/%.o: $(EXE_SRC)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD)

