# a) Build module .o from .h and .cpp
Map.o: Map.cpp Map.h
	g++ -c Map.cpp

# b) Build demo
demo: demo.cpp Map.o
	g++ demo.cpp Map.o -o demo

# c) Run demo
run_demo: demo
	./demo

# d) Build test
test: test.cpp Map.o
	g++ test.cpp Map.o -o test

# e) Run test
run_test: test
	./test

# f) Clean everything
clean:
	del /f /q Map.o demo.exe test.exe log.txt 2>nul || rm -f Map.o demo test log.txt

# g) Rebuild from scratch
rebuild: clean demo test