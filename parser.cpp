#ifdef _MSC_VER
#define _CRT_SECURE_NO_WARNINGS
#endif

#include "parser.h"
#include "lexer.h"
#include "parse_tree_nodes.h"
#include <iostream>
#include <stdlib.h>

using namespace std;

int nextToken = 0;

bool printParse = false;

static int level = -1;

SymbolTableT symbolTable;

bool inSymbolTable(string variableName) {
    SymbolTableT::iterator it;
    it = symbolTable.find(variableName);
    return (it != symbolTable.end());
}

string psp(void) {
    string str("");
    for (int i = 0; i < level; i++)
        str += "|  ";
    return str;
}

void output(string what) {
    if (printParse)
        cout << psp() << "found |" << yytext << "| " << what << endl;
}

bool first_of_program(void);
bool first_of_block(void);
bool first_of_statement(void);
bool first_of_expression(void);
bool first_of_compound_statement(void);
bool first_of_simple_expression(void);
bool first_of_term(void);
bool first_of_factor(void);

ProgramNode *program() {
    if (!first_of_program())
        throw "3: 'PROGRAM' expected";

    output("PROGRAM");
    nextToken = yylex();

    if (printParse)
        cout << psp() << "enter <program>" << endl;
    ++level;
    ProgramNode *newProgramNode = new ProgramNode(level);

    if (nextToken != TOK_IDENT) {
        throw("2: identifier expected");
    }
    output("IDENTIFIER");
    nextToken = yylex();

    if (nextToken != TOK_SEMICOLON) {
        throw("14: ';' expected");
    }
    output("SEMICOLON");
    nextToken = yylex();

    newProgramNode->block = block();

    --level;
    if (printParse)
        cout << psp() << "exit <program>" << endl;

    return newProgramNode;
}

bool first_of_program(void) { return nextToken == TOK_PROGRAM; }

BlockNode *block() {
    if (!first_of_block()) {
        throw("18: <block> does not start with VAR or BEGIN");
    }

    output("BLOCK");

    if (printParse)
        cout << psp() << "enter <block>" << endl;
    ++level;

    BlockNode *newBlockNode = new BlockNode(level);

    if (nextToken == TOK_VAR) {
        nextToken = yylex();

        do {
            if (nextToken != TOK_IDENT) {
                throw("2: identifier expected");
            }
            string variableName = yytext;
            string idName = variableName;

            output("IDENTIFIER");

            nextToken = yylex();

            if (nextToken != TOK_COLON) {
                throw("5: ':' expected");
            }
            output("COLON");
            nextToken = yylex();

            string idType = yytext;

            if (nextToken != TOK_INTEGER && nextToken != TOK_REAL) {
                throw("10: error in type");
            }
            output("TYPE");
            nextToken = yylex();

            if (nextToken != TOK_SEMICOLON) {
                throw("14: ';' expected");
            }
            output("SEMICOLON");

            if (printParse)
                cout << psp() << "-- idName: |" << idName << "| idType: |"
                     << idType << "| --" << endl;

            if (inSymbolTable(variableName)) {
                throw("101: identifier declared twice");
            } else {
                symbolTable[variableName] = 0.0;
            }

            nextToken = yylex();

        } while (nextToken == TOK_IDENT);
    }

    newBlockNode->statements.push_back(compound_statement());

    --level;
    if (printParse)
        cout << psp() << "exit <block>" << endl;

    return newBlockNode;
}

bool first_of_block() { return nextToken == TOK_VAR || nextToken == TOK_BEGIN; }

StatementNode *statement() {
    if (!first_of_statement()) {
        throw("900: illegal first of statement");
    }

    StatementNode *newStatementNode = nullptr;

    switch (nextToken) {
    case TOK_IDENT:
        newStatementNode = assignment_statement();
        break;
    case TOK_BEGIN:
        output("STATEMENT");
        newStatementNode = compound_statement();
        break;
    case TOK_IF:
        newStatementNode = if_statement();
        break;
    case TOK_WHILE:
        newStatementNode = while_statement();
        break;
    case TOK_READ:
        newStatementNode = read_statement();
        break;
    case TOK_WRITE:
        newStatementNode = write_statement();
        break;
    default:
        throw("900: illegal type of statement");
    }

    return newStatementNode;
}

bool first_of_statement() {
    return nextToken == TOK_IDENT || nextToken == TOK_BEGIN ||
           nextToken == TOK_IF || nextToken == TOK_WHILE ||
           nextToken == TOK_READ || nextToken == TOK_WRITE;
}

AssignmentStmtNode *assignment_statement() {
    if (nextToken != TOK_IDENT) {
        throw("2: identifier expected");
    }

    output("STATEMENT");

    if (printParse)
        cout << psp() << "enter <assignment>" << endl;
    ++level;

    string variableName = yytext;
    if (!inSymbolTable(variableName)) {
        throw("104: identifier not declared");
    }
    output("IDENTIFIER");

    if (printParse)
        cout << psp() << variableName << endl;

    nextToken = yylex();
    if (nextToken == TOK_ASSIGN) {
        output("ASSIGN");
    } else {
        throw("51: ':=' expected");
    }

    nextToken = yylex();

    ExprNode *exprNode = expression();

    AssignmentStmtNode *newAssignmentStmtNode =
        new AssignmentStmtNode(level, variableName, exprNode);

    --level;
    if (printParse)
        cout << psp() << "exit <assignment>" << endl;

    return newAssignmentStmtNode;
}

CompoundStmtNode *compound_statement() {
    if (!first_of_compound_statement()) {
        throw("17: 'BEGIN' expected");
    }

    output("BEGIN");

    if (printParse)
        cout << psp() << "enter <compound_stmt>" << endl;
    ++level;

    CompoundStmtNode *newCompoundStmtNode = new CompoundStmtNode(level);

    nextToken = yylex();

    newCompoundStmtNode->statements.push_back(statement());

    while (nextToken == TOK_SEMICOLON) {
        output("SEMICOLON");
        nextToken = yylex();
        newCompoundStmtNode->statements.push_back(statement());
    }

    if (nextToken != TOK_END) {
        throw("13: 'END' expected");
    }

    --level;
    output("END");
    if (printParse)
        cout << psp() << "exit <compound_stmt>" << endl;

    nextToken = yylex();

    return newCompoundStmtNode;
}

bool first_of_compound_statement() { return nextToken == TOK_BEGIN; }

IFStmtNode *if_statement() {
    output("STATEMENT");

    if (printParse)
        cout << psp() << "enter <if>" << endl;
    ++level;

    nextToken = yylex();

    ExprNode *exprNode = expression();

    if (nextToken == TOK_THEN) {
        --level;
        output("THEN");
    } else {
        throw("52: 'THEN' expected");
    }

    if (printParse)
        cout << psp() << "enter <then>" << endl;
    ++level;

    nextToken = yylex();
    StatementNode *thenStmt = statement();

    --level;
    if (printParse)
        cout << psp() << "exit <then>" << endl;

    StatementNode *elseStmt = nullptr;
    if (nextToken == TOK_ELSE) {
        output("ELSE");
        if (printParse)
            cout << psp() << "enter <else>" << endl;
        ++level;
        nextToken = yylex();
        elseStmt = statement();
        --level;
        if (printParse)
            cout << psp() << "exit <else>" << endl;
    }

    IFStmtNode *newIfStmtNode =
        new IFStmtNode(level + 1, exprNode, thenStmt, elseStmt);

    if (printParse)
        cout << psp() << "exit <if>" << endl;

    return newIfStmtNode;
}

WhileStmtNode *while_statement() {

    output("STATEMENT");

    if (printParse)
        cout << psp() << "enter <while>" << endl;
    ++level;

    nextToken = yylex();

    ExprNode *exprNode = expression();
    StatementNode *stmtNode = statement();

    WhileStmtNode *newWhileStmtNode =
        new WhileStmtNode(level, exprNode, stmtNode);

    --level;
    if (printParse)
        cout << psp() << "exit <while>" << endl;

    return newWhileStmtNode;
}

ReadStmtNode *read_statement() {
    string variableName;
    output("STATEMENT");

    if (printParse)
        cout << psp() << "enter <read>" << endl;
    ++level;

    nextToken = yylex();

    if (nextToken == TOK_OPENPAREN) {
        output("OPENPAREN");
        nextToken = yylex();
        if (nextToken == TOK_IDENT) {
            variableName = yytext;
            if (!inSymbolTable(variableName)) {
                throw("104: identifier not declared");
            }

            output("IDENTIFIER");
            if (printParse)
                cout << psp() << variableName << endl;

            nextToken = yylex();
            if (nextToken == TOK_CLOSEPAREN) {
                output("CLOSEPAREN");
            } else {
                throw("4: ')' expected");
            }
        } else {
            throw("2: identifier expected");
        }
    } else {
        throw("9: '(' expected");
    }

    nextToken = yylex();

    ReadStmtNode *readNode = new ReadStmtNode(level, variableName);

    --level;
    if (printParse)
        cout << psp() << "exit <read>" << endl;

    return readNode;
}

WriteStmtNode *write_statement() {
    output("STATEMENT");
    if (printParse)
        cout << psp() << "enter <write>" << endl;
    ++level;

    nextToken = yylex();

    string str_lit;
    WriteStmtNode *writeNode;

    if (nextToken == TOK_OPENPAREN) {
        output("OPENPAREN");
        nextToken = yylex();
        if (nextToken == TOK_IDENT || nextToken == TOK_STRINGLIT) {
            if (nextToken == TOK_IDENT) {
                string variableName = yytext;
                if (!inSymbolTable(variableName)) {
                    throw("104: identifier not declared");
                }
                output("IDENTIFIER");
                str_lit = variableName;
                writeNode = new WriteStmtNode(level, str_lit, "TOK_IDENT");
            } else {
                output("STRINGLIT");
                str_lit = yytext;
                writeNode = new WriteStmtNode(level, str_lit, "TOK_STRINGLIT");
            }
            nextToken = yylex();
            if (nextToken != TOK_CLOSEPAREN) {
                throw("4: ')' expected");
            }
            output("CLOSEPAREN");
            nextToken = yylex();
        } else {
            throw("134: WRITE requires an identifier or string literal");
        }
    } else {
        throw("9: '(' expected");
    }

    --level;
    if (printParse)
        cout << psp() << "exit <write>" << endl;
    return writeNode;
}

ExprNode *expression() {
    if (!first_of_expression()) {
        throw("144: illegal first of expression");
    }

    output("EXPRESSION");
    if (printParse)
        cout << psp() << "enter <expression>" << endl;
    ++level;

    ExprNode *exprNode = new ExprNode(level);

    exprNode->firstTerm = simple_expression();

    switch (nextToken) {
    case TOK_EQUALTO:
        output("EQUALTO");
        if (printParse)
            cout << psp() << yytext << endl;
        nextToken = yylex();
        exprNode->restTermOps.push_back(TOK_EQUALTO);
        exprNode->restTerms.push_back(simple_expression());
        break;
    case TOK_LESSTHAN:
        output("LESSTHAN");
        if (printParse)
            cout << psp() << yytext << endl;
        nextToken = yylex();
        exprNode->restTermOps.push_back(TOK_LESSTHAN);
        exprNode->restTerms.push_back(simple_expression());
        break;
    case TOK_GREATERTHAN:
        output("GREATERTHAN");
        if (printParse)
            cout << psp() << yytext << endl;
        nextToken = yylex();
        exprNode->restTermOps.push_back(TOK_GREATERTHAN);
        exprNode->restTerms.push_back(simple_expression());
        break;
    case TOK_NOTEQUALTO:
        output("NOTEQUALTO");
        if (printParse)
            cout << psp() << yytext << endl;
        nextToken = yylex();
        exprNode->restTermOps.push_back(TOK_NOTEQUALTO);
        exprNode->restTerms.push_back(simple_expression());
        break;
    }

    --level;
    if (printParse)
        cout << psp() << "exit <expression>" << endl;

    return exprNode;
}

bool first_of_expression() { return first_of_simple_expression(); }

SimpleExprNode *simple_expression() {
    if (!first_of_simple_expression()) {
        throw("901: illegal first of simple expression");
    }

    output("SIMPLE_EXP");

    if (printParse)
        cout << psp() << "enter <simple_exp>" << endl;
    ++level;

    SimpleExprNode *simpleExprNode = new SimpleExprNode(level);

    simpleExprNode->firstTerm = term();

    while (nextToken == TOK_PLUS || nextToken == TOK_MINUS ||
           nextToken == TOK_OR) {
        if (nextToken == TOK_PLUS) {
            output("PLUS");
            if (printParse)
                cout << psp() << yytext << endl;
            simpleExprNode->restTermOps.push_back(TOK_PLUS);
        } else if (nextToken == TOK_MINUS) {
            output("MINUS");
            if (printParse)
                cout << psp() << yytext << endl;
            simpleExprNode->restTermOps.push_back(TOK_MINUS);
        } else if (nextToken == TOK_OR) {
            output("OR");
            simpleExprNode->restTermOps.push_back(TOK_OR);
        }

        nextToken = yylex();
        simpleExprNode->restTerms.push_back(term());
    }

    --level;
    if (printParse)
        cout << psp() << "exit <simple_exp>" << endl;

    return simpleExprNode;
}

bool first_of_simple_expression() { return first_of_term(); }

TermNode *term() {
    if (!first_of_term()) {
        throw("902: illegal first of term");
    }

    output("TERM");
    if (printParse)
        cout << psp() << "enter <term>" << endl;
    ++level;

    TermNode *termNode = new TermNode(level);

    termNode->firstFactor = factor();

    while (nextToken == TOK_MULTIPLY || nextToken == TOK_DIVIDE ||
           nextToken == TOK_AND) {
        if (nextToken == TOK_MULTIPLY) {
            output("MULTIPLY");
            if (printParse)
                cout << psp() << yytext << endl;
            termNode->restFactorOps.push_back(TOK_MULTIPLY);
        } else if (nextToken == TOK_DIVIDE) {
            output("DIVIDE");
            if (printParse)
                cout << psp() << yytext << endl;
            termNode->restFactorOps.push_back(TOK_DIVIDE);
        } else if (nextToken == TOK_AND) {
            output("AND");
            termNode->restFactorOps.push_back(TOK_AND);
        }

        nextToken = yylex();
        termNode->restFactors.push_back(factor());
    }

    --level;
    if (printParse)
        cout << psp() << "exit <term>" << endl;

    return termNode;
}

bool first_of_term() { return first_of_factor(); }

FactorNode *factor() {
    if (!first_of_factor())
        throw("903: illegal first of factor");

    output("FACTOR");
    if (printParse)
        cout << psp() << "enter <factor>" << endl;
    ++level;

    FactorNode *factorNode = nullptr;
    string variableName;

    switch (nextToken) {
    case TOK_INTLIT:
        output("INTLIT");
        if (printParse)
            cout << psp() << yytext << endl;
        factorNode = new IntLitNode(level, atoi(yytext));
        nextToken = yylex();
        break;
    case TOK_FLOATLIT:
        output("FLOATLIT");
        if (printParse)
            cout << psp() << yytext << endl;
        factorNode = new FloatLitNode(level, atof(yytext));
        nextToken = yylex();
        break;
    case TOK_IDENT:
        variableName = yytext;
        output("IDENTIFIER");
        if (printParse)
            cout << psp() << variableName << endl;
        if (!inSymbolTable(variableName)) {
            throw("104: identifier not declared");
        }
        factorNode = new IdNode(level, variableName);
        nextToken = yylex();
        break;
    case TOK_OPENPAREN:
        output("OPENPAREN");
        if (printParse)
            cout << psp() << yytext << endl;
        nextToken = yylex();
        factorNode = new NestedExprNode(level, expression());
        if (nextToken != TOK_CLOSEPAREN) {
            throw("4: ')' expected");
        }
        output("CLOSEPAREN");
        nextToken = yylex();
        break;
    case TOK_NOT:
        output("NOT");
        nextToken = yylex();
        factorNode = new NotNode(level, factor());
        break;
    case TOK_MINUS:
        output("MINUS");
        if (printParse)
            cout << psp() << yytext << endl;
        nextToken = yylex();
        factorNode = new MinusNode(level, factor());
        break;
    default:
        throw("903: illegal type of factor");
    }

    --level;
    if (printParse)
        cout << psp() << "exit <factor>" << endl;

    return factorNode;
}

bool first_of_factor() {
    return nextToken == TOK_INTLIT || nextToken == TOK_FLOATLIT ||
           nextToken == TOK_IDENT || nextToken == TOK_OPENPAREN ||
           nextToken == TOK_NOT || nextToken == TOK_MINUS;
}
