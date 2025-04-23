#ifdef _MSC_VER
#define _CRT_SECURE_NO_WARNINGS
#endif

#include "lexer.h"
#include "parse_tree_nodes.h"
#include "parser.h"
#include <cstring>
#include <iostream>
#include <stdio.h>

using namespace std;

extern "C" {
extern FILE *yyin;
extern FILE *yyout;
extern int yyleng;
extern char *yytext;
extern int yylineno;
extern int yylex();
extern int yylex_destroy();
}

extern int nextToken;

bool printSymbolTable = false;

int main(int argc, char *argv[]) {
    bool printTree = false;
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-p") == 0) {
            printParse = !printParse;
        }
        if (strcmp(argv[i], "-t") == 0) {
            printTree = !printTree;
        }
        if (strcmp(argv[i], "-d") == 0) {
            printDelete = !printDelete;
        }
        if (strcmp(argv[i], "-s") == 0) {
            printSymbolTable = !printSymbolTable;
        }
    }

    if (argc > 1) {
        printf("INFO: Using the %s file for input\n", argv[1]);
        yyin = fopen(argv[1], "r");
    }

    ProgramNode *root = nullptr;

    if (!yyin) {
        printf("ERROR: input file not found\n");
        return EXIT_FAILURE;
    }

    yyout = stdout;

    nextToken = yylex();

    try {
        root = program();

        if (nextToken != TOK_EOF)
            throw "end of file expected, but there is more here!";
    } catch (char const *errmsg) {
        cout << endl << "***ERROR:" << endl;
        cout << "On line number " << yylineno << ", near |" << yytext
             << "|, error type ";
        cout << errmsg << endl;
        return EXIT_FAILURE;
    }

    cout << endl << "=== GO BULLDOGS! Your parse was successful! ===" << endl;

    root->interpret();

    if (printTree) {
        cout << endl << "*** Print the Tree ***" << endl;
        cout << *root << endl << endl;
    }

    if (printSymbolTable) {
        cout << endl << "*** Print the Symbol Table ***" << endl;
        cout << "Symbol Table:" << endl;
        for (auto &entry : symbolTable) {
            cout << entry.first << " = " << entry.second << endl;
        }
    }

    if (yyin) {
        fclose(yyin);
    }

    yylex_destroy();

    cout << endl;

    if (printDelete) {
        cout << "*** Delete the Tree ***" << endl;
    }

    delete root;
    root = nullptr;

    return (EXIT_SUCCESS);
}
