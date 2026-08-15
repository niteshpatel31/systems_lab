file:=main.cpp
std:=17
flag:= -g -Wall -Werror -Wpedantic
lib:= -lfmt
bin:=main

.PHONY: all build run

all: build run

build:
	@g++ $(file) $(lib) -std=c++$(std) -o $(bin)

run:
	@exec $(bin)

