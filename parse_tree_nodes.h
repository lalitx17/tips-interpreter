#ifndef PARSE_TREE_NODES_H
#define PARSE_TREE_NODES_H

#include "lexer.h"
#include <iostream>
#include <string>
#include <vector>

using namespace std;

extern bool printDelete;

class ProgramNode;
class BlockNode;
class ExprNode;
class SimpleExprNode;
class TermNode;

class FactorNode;
class StatementNode;

class IntLitNode;
class FloatLitNode;
class IdNode;
class NestedExprNode;
class NotNode;
class MinusNode;

class AssignmentStmtNode;
class CompoundStmtNode;
class IfStmtNode;
class WhileStmtNode;
class ReadStmtNode;
class WriteStmtNode;

class ProgramNode {
  public:
    int _level = 0;
    BlockNode *block = nullptr;

    ProgramNode(int level);
    ~ProgramNode();
    void printTo(ostream &os);
    float interpret();
};

ostream &operator<<(ostream &, ProgramNode &);

class BlockNode {
  public:
    int _level = 0;
    vector<CompoundStmtNode *> statements;

    BlockNode(int level);
    ~BlockNode();
    void printTo(ostream &os);
    float interpret();
};

ostream &operator<<(ostream &, BlockNode &);

class StatementNode {
  public:
    int _level = 0;
    virtual void printTo(ostream &os) = 0;
    virtual float interpret() = 0;
    virtual ~StatementNode();
};

ostream &operator<<(ostream &, StatementNode &);

class AssignmentStmtNode : public StatementNode {
  public:
    string *identifier = nullptr;
    ExprNode *exprPtr = nullptr;

    AssignmentStmtNode(int level, string id, ExprNode *expr);
    ~AssignmentStmtNode();
    float interpret();
    void printTo(ostream &os);
};

class CompoundStmtNode : public StatementNode {
  public:
    vector<StatementNode *> statements;

    CompoundStmtNode(int level);
    ~CompoundStmtNode();
    float interpret();
    void printTo(ostream &os);
};

class IFStmtNode : public StatementNode {
  public:
    ExprNode *expr = nullptr;
    StatementNode *thenStmt = nullptr;
    StatementNode *elseStmt = nullptr;

    IFStmtNode(int level, ExprNode *expr, StatementNode *thenStmt,
               StatementNode *elseStmt);
    ~IFStmtNode();
    float interpret();
    void printTo(ostream &os);
};

class WhileStmtNode : public StatementNode {
  public:
    ExprNode *expr = nullptr;
    StatementNode *stmt = nullptr;

    WhileStmtNode(int level, ExprNode *expr, StatementNode *stmt);
    ~WhileStmtNode();
    float interpret();
    void printTo(ostream &os);
};

class ReadStmtNode : public StatementNode {
  public:
    string *identifier = nullptr;

    ReadStmtNode(int level, string id);
    ~ReadStmtNode();
    float interpret();
    void printTo(ostream &os);
};

class WriteStmtNode : public StatementNode {
  public:
    string *identifier = nullptr;
    string *str_lit = nullptr;
    WriteStmtNode(int level, string id, string Token);
    ~WriteStmtNode();
    void printTo(ostream &os);
    float interpret();
};

class ExprNode {
  public:
    int _level = 0;
    SimpleExprNode *firstTerm = nullptr;
    vector<int> restTermOps;
    vector<SimpleExprNode *> restTerms;

    ExprNode(int level);
    ~ExprNode();
    float interpret();
};
ostream &operator<<(ostream &, ExprNode &);

class SimpleExprNode {
  public:
    int _level = 0;
    TermNode *firstTerm = nullptr;
    vector<int> restTermOps;
    vector<TermNode *> restTerms;

    SimpleExprNode(int level);
    ~SimpleExprNode();
    float interpret();
};

ostream &operator<<(ostream &, SimpleExprNode &);

class TermNode {
  public:
    int _level = 0;
    FactorNode *firstFactor = nullptr;
    vector<int> restFactorOps;
    vector<FactorNode *> restFactors;

    TermNode(int level);
    ~TermNode();
    float interpret();
};
ostream &operator<<(ostream &, TermNode &);

class FactorNode {
  public:
    int _level = 0;

    virtual void printTo(ostream &os) = 0;
    virtual float interpret() = 0;
    virtual ~FactorNode();
};
ostream &operator<<(ostream &, FactorNode &);

class IntLitNode : public FactorNode {
  public:
    int int_literal = 0;

    IntLitNode(int level, int value);
    ~IntLitNode();
    float interpret();
    void printTo(ostream &os);
};

class FloatLitNode : public FactorNode {
  public:
    float float_literal = 0.0;

    FloatLitNode(int level, float value);
    ~FloatLitNode();
    void printTo(ostream &os);
    float interpret();
};

class IdNode : public FactorNode {
  public:
    string *id = nullptr;

    IdNode(int level, string name);
    ~IdNode();
    void printTo(ostream &os);
    float interpret();
};

class NestedExprNode : public FactorNode {
  public:
    ExprNode *exprPtr = nullptr;

    NestedExprNode(int level, ExprNode *en);
    void printTo(ostream &os);
    ~NestedExprNode();
    float interpret();
};

class NotNode : public FactorNode {
  public:
    FactorNode *factor = nullptr;
    NotNode(int level, FactorNode *f);
    void printTo(ostream &os);
    float interpret();
    ~NotNode();
};

class MinusNode : public FactorNode {
  public:
    FactorNode *factor = nullptr;
    MinusNode(int level, FactorNode *f);
    void printTo(ostream &os);
    float interpret();
    ~MinusNode();
};

#endif /* PARSE_TREE_NODES_H */
