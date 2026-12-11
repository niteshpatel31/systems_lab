CXX      := g++
CXXFLAGS := -std=c++23 -g -Wall -Werror -Wextra -fsanitize=address,undefined
LDFLAGS  := -lfmt

file     ?= test.cpp 
TARGET   := main 
DEPS     := $(wildcard *.hpp *.h)

.PHONY: run clean FORCE

run: $(TARGET)
	@./$(TARGET)
$(TARGET): $(file) $(DEPS) FORCE
	@if [ "$$(cat .last_src 2>/dev/null)" != "$(file)" ] || [ "$(file)" -nt "$(TARGET)" ] || [ ! -f "$(TARGET)" ]; then \
		$(CXX) $(CXXFLAGS) $(file) -o $(TARGET) $(LDFLAGS) && echo "$(file)" > .last_src; \
	fi

FORCE:

clean:
	@rm -rf *.o $(TARGET) output .last_src
