CXX = g++
CXXFLAGS = -O4 -Wall -std=c++23
OBJS = main.o Parser.o Lexer.o 

debug: CXXFLAGS = -O0 -g3 -Wall -std=c++23
debug: all

run: Parser
	./parser "./data.json"

all: Parser

main.o: main.cpp
	$(CXX) $(CXXFLAGS) -c main.cpp

Parser: $(OBJS)
	$(CXX) $(CXXFLAGS) -o Parser $(OBJS)

Parser.o: Parser.h Parser.cpp Lexer.h
	$(CXX) $(CXXFLAGS) -c Parser.cpp

Lexer.o: Lexer.h Lexer.cpp
	$(CXX) $(CXXFLAGS) -c Lexer.cpp

clean:
	rm -f *.o Parser
