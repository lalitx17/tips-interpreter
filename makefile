LEX      = flex
CXX      = g++
CC       = gcc
RM       = rm
CXXFLAGS = -g
CXXFLAGS = -g -Wno-c++11-extensions
CXXFLAGS = -g -std=c++11
CCFLAGS  = -g
.PRECIOUS = *.l *.h *.cpp [Mm]akefile

tips: lex.yy.o driver.o parser.o parse_tree_nodes.o
	$(CXX) $(CXXFLAGS) -o tips lex.yy.o driver.o parser.o parse_tree_nodes.o

driver.o: driver.cpp parser.h parse_tree_nodes.h lexer.h
	$(CXX) $(CXXFLAGS) -o driver.o -c driver.cpp

parser.o: parser.cpp parser.h lexer.h parse_tree_nodes.h
	$(CXX) $(CXXFLAGS) -o parser.o -c parser.cpp

parse_tree_nodes.o: parse_tree_nodes.cpp parse_tree_nodes.h lexer.h parser.h
	$(CXX) $(CXXFLAGS) -o parse_tree_nodes.o -c parse_tree_nodes.cpp

lex.yy.o: lex.yy.c lexer.h
	$(CC) $(CCFLAGS) -o lex.yy.o -c lex.yy.c

lex.yy.c: rules.l lexer.h
	$(LEX) -o lex.yy.c rules.l

clean: 
	$(RM) *.o lex.yy.c tips

ring:
	ls $(.PRECIOUS)
