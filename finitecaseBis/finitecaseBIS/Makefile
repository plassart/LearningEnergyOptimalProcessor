CC = clang++ --std=GNU99 --std=c++14
CFLAGS= -W
DEPS = backward_resolution.hpp parser.hpp
OBJ = backward_resolution.o parser.o main.o

%.o: %.c $(DEPS)
	$(CC) -c -o $@ $< $(CFLAGS) -lboost_filesystem -lboost_system

main: $(OBJ)
	gcc -o $@ $^ $(CFLAGS) /Users/stephan/WORKSPACE/these/finite_case/data_taches/Example3_UNETache.txt -lboost_filesystem -lboost_system

clean:
	rm -rf *.o $(BINARY)
