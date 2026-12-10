CXX=g++
CXXFLAGS=-g -std=c++1z -I$(shell brew --prefix boost)/include
BIN=main

SRC=$(wildcard *.cpp)
OBJ=$(SRC:%.cpp=%.o)

all: $(BIN)

$(BIN): $(OBJ)
	$(CXX) $(CXXFLAGS) $(LDFLAGS) -o $@ $^ $(LDLIBS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

DATA = ../data_taches/ExampleDeadline10.txt

run: $(BIN)
	./$(BIN) $(DATA)

.PHONY: all run clean 

clean:
	rm -f *.o
	rm $(BIN)
