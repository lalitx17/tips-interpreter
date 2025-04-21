
#ifndef PARSER_H
#define PARSER_H

#include "parse_tree_nodes.h"
#include <iostream>
#include <map>
#include <string>

using namespace std;

typedef map<string, float> SymbolTableT;
extern SymbolTableT symbolTable;

extern int nextToken;
extern bool printParse;

extern "C" {
extern int yylex();
extern char *yytext;
}

ProgramNode *program();
bool first_of_program();
BlockNode *block();
bool first_of_block();
StatementNode *statement();
bool first_of_statement();
AssignmentStmtNode *assignment_statement();
CompoundStmtNode *compound_statement();
bool first_of_compound_statement();
IFStmtNode *if_statement();
WhileStmtNode *while_statement();
ReadStmtNode *read_statement();
WriteStmtNode *write_statement();
ExprNode *expression();
bool first_of_expression();
SimpleExprNode *simple_expression();
bool first_of_simple_expression();
TermNode *term();
bool first_of_term();
FactorNode *factor();
bool first_of_factor();

#endif
