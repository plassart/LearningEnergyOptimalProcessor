CC = clang++
CFLAGS= -W -std=c++17
DEPS = backward_resolution.hpp parser.hpp
OBJ = backward_resolution.o parser.o main.o
LDFLAGS = -I/opt/homebrew/include -L/opt/homebrew/lib

%.o: %.c $(DEPS)
	$(CC) -c -o $@ $< $(CFLAGS) -lboost_filesystem -lboost_system

main: $(OBJ)
	gcc -o $@ $^ $(CFLAGS) ../data_taches/Example3_UNETache.txt -lboost_filesystem -lboost_system
