solution: build
	./main input.txt

test: build
	./main test.txt

build: main.c
	clang -o main main.c -lm

build2: solution.c
	clang -o solution solution.c
