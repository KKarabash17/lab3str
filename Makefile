CXX=g++ 
CXXFLAGS= -g -Isrc
build/lab3.o: lab3.cpp | build
	$(CXX) $(CXXFLAGS) -c -o build/lab3.o lab3.cpp
build/matrix.o: src/matrix.cpp src/matrix.hpp | build 
	$(CXX) $(CXXFLAGS) -c -o build/matrix.o src/matrix.cpp 
build/string.o: src/string.cpp src/string.hpp | build 
	$(CXX) $(CXXFLAGS) -c -o build/string.o src/string.cpp
build/WorkerDb.o: src/WorkerDb.cpp src/WorkerDb.hpp | build
	$(CXX) $(CXXFLAGS) -c -o build/WorkerDb.o src/WorkerDb.cpp
build/notification.o: src/notification.hpp src/notification.cpp | build
	$(CXX) $(CXXFLAGS) -c -o build/notification.o src/notification.cpp
build/Basefile.o: src/Basefile.cpp src/Basefile.hpp | build
	$(CXX) $(CXXFLAGS) -c -o build/Basefile.o src/Basefile.cpp
build/BoolArray.o: src/BoolArray.cpp src/BoolArray.hpp | build
	$(CXX) $(CXXFLAGS) -c -o build/BoolArray.o src/BoolArray.cpp
lab3: build/lab3.o build/matrix.o build/string.o build/WorkerDb.o build/notification.o build/Basefile.o build/BoolArray.o
	$(CXX) $(CXXFLAGS) -o lab3 build/lab3.o build/string.o build/matrix.o build/WorkerDb.o build/notification.o build/Basefile.o build/BoolArray.o
build/leaks.out: lab3.cpp src/matrix.cpp src/string.cpp src/WorkerDb.cpp src/notification.cpp src/Basefile.cpp src/BoolArray.cpp
	mkdir -p build
	$(CXX) $(CXXFLAGS) -fsanitize=address lab3.cpp src/matrix.cpp src/string.cpp src/WorkerDb.cpp src/notification.cpp src/Basefile.cpp src/BoolArray.cpp -o build/leaks.out
leaks: build/leaks.out 
	./build/leaks.out 

#Tests
build/test: build/test.o build/notification.o
	$(CXX) $(CXXFLAGS) -o build/test build/test.o build/notification.o
build/test.o: test/test.cpp  | build
	$(CXX) $(CXXFLAGS) -c -o build/test.o test/test.cpp

test: build/test 
	./build/test
build:
	mkdir -p build
clean:
	rm -f build/*.o build/*.out lab3
