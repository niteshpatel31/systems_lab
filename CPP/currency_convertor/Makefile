bin       := currency_convertor

src_dir   := src
obj_dir   := build

files     := $(shell find $(src_dir) -name '*.cpp')
objects   := $(patsubst $(src_dir)/%.cpp,$(obj_dir)/%.o,$(files))
deps      := $(objects:.o=.d)

CXX       := g++

lib       := -lfmt -limgui -lGL -lglfw

SANITIZE  := -fsanitize=address -fsanitize=undefined

DEBUG     := -g3 -O0
RELEASE   := -O3 -DNDEBUG

CXXFLAGS  := -std=c++20 \
             -Wall \
             -Wextra \
             -Werror \
             -MMD \
             -MP

LDFLAGS   := $(lib)

.PHONY: all build debug release run clean rebuild FORCE

all: build run

build: debug

debug: CXXFLAGS += $(DEBUG)

release: CXXFLAGS += $(RELEASE)

debug release: $(bin)

$(bin): $(objects)
	@$(CXX) $^ -o $@ $(LDFLAGS)

$(obj_dir)/%.o: $(src_dir)/%.cpp
	@mkdir -p $(dir $@)
	@$(CXX) $(CXXFLAGS) -c $< -o $@

run: build
	@./$(bin)

clean:
	rm -rf $(obj_dir) $(bin)

rebuild: clean build

-include $(deps)
