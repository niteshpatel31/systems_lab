file:=Test
run: build

build:
	kotlinc $(file).kt -Werror && kotlin $(file)Kt.class

clean:
	rm -rf *.class

.PHONY: run build clean

