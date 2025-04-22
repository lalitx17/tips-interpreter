#include "parse_tree_nodes.h"
#include "parser.h"
#include <map>
#define EPSILON 0.001

static bool truth(float F) { return !((F > -EPSILON) && (F < EPSILON)); }

bool printDelete = false;

static void indent(int level) {
    for (int i = 0; i < level; i++)
        cout << ("|  ");
}
FactorNode::~FactorNode() {}
ostream &operator<<(ostream &os, FactorNode &fn) {
    os << endl;
    indent(fn._level);
    os << "(factor ";
    fn.printTo(os);
    os << endl;
    indent(fn._level);
    os << "factor) ";
    return os;
}
IdNode::IdNode(int level, string name) {
    _level = level;
    id = new string(name);
}
IdNode::~IdNode() {
    if (printDelete)
        cout << "Deleting FactorNode:IdNode" << endl;
    delete id;
    id = nullptr;
}
void IdNode::printTo(ostream &os) { os << "( IDENT: " << *id << " ) "; }

float IdNode::interpret() {
    auto it = symbolTable.find(*id);
    if (it != symbolTable.end()) {
        return it->second;
    } else {
        cout << "Error: Identifier " << *id << " not found in symbol table."
             << endl;
        return 0.0;
    }
}
IntLitNode::IntLitNode(int level, int value) {
    _level = level;
    int_literal = value;
}
IntLitNode::~IntLitNode() {
    if (printDelete)
        cout << "Deleting FactorNode:IntLitNode" << endl;
}
void IntLitNode::printTo(ostream &os) {
    os << "( INTLIT: " << int_literal << " ) ";
}

float IntLitNode::interpret() { return int_literal; }
FloatLitNode::FloatLitNode(int level, float value) {
    _level = level;
    float_literal = value;
}
FloatLitNode::~FloatLitNode() {
    if (printDelete)
        cout << "Deleting FactorNode:FloatLitNode" << endl;
}

void FloatLitNode::printTo(ostream &os) {
    os << "( FLOATLIT: " << float_literal << " ) ";
}

float FloatLitNode::interpret() { return float_literal; }

NestedExprNode::NestedExprNode(int level, ExprNode *en) {
    _level = level;
    exprPtr = en;
}
void NestedExprNode::printTo(ostream &os) {
    os << "( ";
    os << *exprPtr;
    os << ") ";
}
NestedExprNode::~NestedExprNode() {
    if (printDelete)
        cout << "Deleting FactorNode:NestedExprNode" << endl;
    delete exprPtr;
    exprPtr = nullptr;
}

float NestedExprNode::interpret() { return exprPtr->interpret(); }
NotNode::NotNode(int level, FactorNode *f) {
    _level = level;
    factor = f;
}

void NotNode::printTo(ostream &os) {
    os << "(NOT ";
    os << *factor;
    os << ") ";
}

NotNode::~NotNode() {
    if (printDelete)
        cout << "Deleting FactorNode:NotNode" << endl;
    delete factor;
    factor = nullptr;
}

float NotNode::interpret() { return !factor->interpret(); }
MinusNode::MinusNode(int level, FactorNode *f) {
    _level = level;
    factor = f;
}

void MinusNode::printTo(ostream &os) {
    os << "(- ";
    os << *factor;
    os << ") ";
}

MinusNode::~MinusNode() {
    if (printDelete)
        cout << "Deleting FactorNode:MinusNode" << endl;
    delete factor;
    factor = nullptr;
}

float MinusNode::interpret() { return -factor->interpret(); }
StatementNode::~StatementNode() {}
ostream &operator<<(ostream &os, StatementNode &sn) {
    os << endl;
    sn.printTo(os);
    return os;
}
AssignmentStmtNode::AssignmentStmtNode(int level, string id, ExprNode *expr) {
    _level = level;
    identifier = new string(id);
    exprPtr = expr;
}
AssignmentStmtNode::~AssignmentStmtNode() {
    if (printDelete)
        cout << "Deleting StatementNode:AssignmentStmtNode" << endl;
    delete identifier;
    identifier = nullptr;
    delete exprPtr;
    exprPtr = nullptr;
}
void AssignmentStmtNode::printTo(ostream &os) {
    indent(_level);
    os << "(assignment_stmt ";
    os << "( " << *identifier << " :=" << " ) ";
    os << *exprPtr;
    os << endl;
    indent(_level);
    os << "assignment_stmt) ";
}

float AssignmentStmtNode::interpret() {
    float value = exprPtr->interpret();
    symbolTable[*identifier] = value;
    return value;
}
CompoundStmtNode::CompoundStmtNode(int level) { _level = level; }
CompoundStmtNode::~CompoundStmtNode() {
    if (printDelete)
        cout << "Deleting StatementNode:CompoundStmtNode" << endl;
    int length = statements.size();
    for (int i = 0; i < length; ++i) {
        delete statements[i];
        statements[i] = nullptr;
    }
}
void CompoundStmtNode::printTo(ostream &os) {
    indent(_level);
    os << "(compound_stmt ";
    int length = statements.size();
    for (int i = 0; i < length; ++i) {
        os << *statements[i];
    }
    os << endl;
    indent(_level);
    os << "compound_stmt) ";
}

float CompoundStmtNode::interpret() {
    int length = statements.size();
    for (int i = 0; i < length; ++i) {
        statements[i]->interpret();
    }
    return 0;
}
IFStmtNode::IFStmtNode(int level, ExprNode *expr, StatementNode *thenStmt,
                       StatementNode *elseStmt) {
    _level = level;
    this->expr = expr;
    this->thenStmt = thenStmt;
    this->elseStmt = elseStmt;
}
IFStmtNode::~IFStmtNode() {
    if (printDelete)
        cout << "Deleting StatementNode:IfStmtNode" << endl;
    delete expr;
    expr = nullptr;
    delete thenStmt;
    thenStmt = nullptr;
    delete elseStmt;
    elseStmt = nullptr;
}
void IFStmtNode::printTo(ostream &os) {
    indent(_level);
    os << "(if_stmt ";
    os << *expr;
    os << endl;
    indent(_level);
    os << "(then ";
    os << *thenStmt;
    os << endl;
    indent(_level);
    os << "then) ";
    if (elseStmt != nullptr) {
        os << endl;
        indent(_level);
        os << "(else ";
        os << *elseStmt;
        os << endl;
        indent(_level);
        os << "else) ";
    }
    os << endl;
    indent(_level);
    os << "if_stmt) ";
}

float IFStmtNode::interpret() {
    if (expr->interpret()) {
        thenStmt->interpret();
    } else if (elseStmt != nullptr) {
        elseStmt->interpret();
    }
    return 0;
}
WhileStmtNode::WhileStmtNode(int level, ExprNode *expr, StatementNode *stmt) {
    _level = level;
    this->expr = expr;
    this->stmt = stmt;
}
WhileStmtNode::~WhileStmtNode() {
    if (printDelete)
        cout << "Deleting StatementNode:WhileStmtNode" << endl;
    delete expr;
    expr = nullptr;
    delete stmt;
    stmt = nullptr;
}

void WhileStmtNode::printTo(ostream &os) {
    indent(_level);
    os << "(while_stmt ";
    os << *expr;
    os << *stmt;
    os << endl;
    indent(_level);
    os << "while_stmt) ";
}

float WhileStmtNode::interpret() {
    while (expr->interpret()) {
        stmt->interpret();
    }
    return 0;
}

ReadStmtNode::ReadStmtNode(int level, string id) {
    _level = level;
    identifier = new string(id);
}
ReadStmtNode::~ReadStmtNode() {
    if (printDelete)
        cout << "Deleting StatementNode:ReadStmtNode" << endl;
    delete identifier;
    identifier = nullptr;
}
void ReadStmtNode::printTo(ostream &os) {
    indent(_level);
    os << "(read_stmt ";
    os << "( " << *identifier << " ) ";
    os << endl;
    indent(_level);
    os << "read_stmt) ";
}

float ReadStmtNode::interpret() {
    float value;
    cin >> value;
    symbolTable[*identifier] = value;
    return 0;
}

WriteStmtNode::WriteStmtNode(int level, string id, string Token) {
    _level = level;
    if (Token == "TOK_IDENT")
        identifier = new string(id);
    else
        str_lit = new string(id);
}

WriteStmtNode::~WriteStmtNode() {
    if (printDelete)
        cout << "Deleting StatementNode:WriteStmtNode" << endl;
    delete identifier;
    delete str_lit;
}

void WriteStmtNode::printTo(ostream &os) {
    indent(_level);
    os << "(write_stmt ";
    if (identifier)
        os << "( " << *identifier << " ) ";
    else if (str_lit)
        os << "( " << *str_lit << " ) ";

    os << endl;
    indent(_level);
    os << "write_stmt) ";
}

float WriteStmtNode::interpret() {
    if (identifier) {
        auto it = symbolTable.find(*identifier);
        if (it != symbolTable.end()) {
            cout << it->second << endl;
            return 0;
        } else {
            cout << "Error: Identifier " << *identifier
                 << " not found in symbol table." << endl;
            return 0;
        }
    } else if (str_lit) {
        cout << *str_lit << endl;
        return 0;
    }
    return 0;
}

TermNode::TermNode(int level) { _level = level; }
ostream &operator<<(ostream &os, TermNode &tn) {
    os << endl;
    indent(tn._level);
    os << "(term ";
    os << *(tn.firstFactor);

    int length = tn.restFactorOps.size();
    for (int i = 0; i < length; ++i) {
        int op = tn.restFactorOps[i];
        if (op == TOK_MULTIPLY) {
            os << endl;
            indent(tn._level);
            os << "* ";
        } else {
            os << endl;
            indent(tn._level);
            os << "/ ";
        }
        os << *(tn.restFactors[i]);
    }
    os << endl;
    indent(tn._level);
    os << "term) ";
    return os;
}
TermNode::~TermNode() {
    if (printDelete)
        cout << "Deleting TermNode" << endl;
    delete firstFactor;
    firstFactor = nullptr;

    int length = restFactorOps.size();
    for (int i = 0; i < length; ++i) {
        delete restFactors[i];
        restFactors[i] = nullptr;
    }
}

float TermNode::interpret() {
    float result = firstFactor->interpret();
    int length = restFactorOps.size();
    for (int i = 0; i < length; ++i) {
        int op = restFactorOps[i];
        if (op == TOK_MULTIPLY)
            result *= restFactors[i]->interpret();
        else if (op == TOK_DIVIDE) {
            float divisor = restFactors[i]->interpret();
            if (divisor == 0) {
                cout << "Error: Division by zero" << endl;
                return 0;
            }
            result /= divisor;
        } else if (op == TOK_AND)
            result = truth(result) && truth(restFactors[i]->interpret());
    }
    return result;
}
ExprNode::ExprNode(int level) { _level = level; }
ostream &operator<<(ostream &os, ExprNode &en) {
    os << endl;
    indent(en._level);
    os << "(expression ";
    os << *(en.firstTerm);

    int length = en.restTermOps.size();
    for (int i = 0; i < length; ++i) {
        int op = en.restTermOps[i];
        if (op == TOK_EQUALTO) {
            os << endl;
            indent(en._level);
            os << "= ";
        } else if (op == TOK_LESSTHAN) {
            os << endl;
            indent(en._level);
            os << "< ";
        } else if (op == TOK_GREATERTHAN) {
            os << endl;
            indent(en._level);
            os << "> ";
        } else if (op == TOK_NOTEQUALTO) {
            os << endl;
            indent(en._level);
            os << "<> ";
        }
        os << *(en.restTerms[i]);
    }
    os << endl;
    indent(en._level);
    os << "expression) ";
    return os;
}
ExprNode::~ExprNode() {
    if (printDelete)
        cout << "Deleting ExpressionNode" << endl;
    delete firstTerm;
    firstTerm = nullptr;

    int length = restTermOps.size();
    for (int i = 0; i < length; ++i) {
        delete restTerms[i];
        restTerms[i] = nullptr;
    }
}

float ExprNode::interpret() {
    float result = firstTerm->interpret();
    int length = restTermOps.size();
    for (int i = 0; i < length; ++i) {
        int op = restTermOps[i];
        if (op == TOK_EQUALTO)
            result = result == restTerms[i]->interpret();
        else if (op == TOK_LESSTHAN)
            result = result < restTerms[i]->interpret();
        else if (op == TOK_GREATERTHAN)
            result = result > restTerms[i]->interpret();
        else if (op == TOK_NOTEQUALTO)
            result = result != restTerms[i]->interpret();
    }
    return result;
}

SimpleExprNode::SimpleExprNode(int level) { _level = level; }
ostream &operator<<(ostream &os, SimpleExprNode &sen) {
    os << endl;
    indent(sen._level);
    os << "(simple_exp ";
    os << *(sen.firstTerm);

    int length = sen.restTermOps.size();
    for (int i = 0; i < length; ++i) {
        int op = sen.restTermOps[i];
        if (op == TOK_PLUS) {
            os << endl;
            indent(sen._level);
            os << "+ ";
        } else {
            os << endl;
            indent(sen._level);
            os << "- ";
        }
        os << *(sen.restTerms[i]);
    }
    os << endl;
    indent(sen._level);
    os << "simple_exp) ";
    return os;
}
SimpleExprNode::~SimpleExprNode() {
    if (printDelete)
        cout << "Deleting SimpleExpNode" << endl;
    delete firstTerm;
    firstTerm = nullptr;

    int length = restTermOps.size();
    for (int i = 0; i < length; ++i) {
        delete restTerms[i];
        restTerms[i] = nullptr;
    }
}

float SimpleExprNode::interpret() {
    float result = firstTerm->interpret();
    int length = restTermOps.size();
    for (int i = 0; i < length; ++i) {
        int op = restTermOps[i];
        if (op == TOK_PLUS)
            result += restTerms[i]->interpret();
        else if (op == TOK_MINUS)
            result -= restTerms[i]->interpret();
        else if (op == TOK_OR)
            result = truth(result) || truth(restTerms[i]->interpret());
    }
    return result;
}
BlockNode::BlockNode(int level) { _level = level; }
BlockNode::~BlockNode() {
    if (printDelete)
        cout << "Deleting BlockNode" << endl;
    int length = statements.size();
    for (int i = 0; i < length; ++i) {
        delete statements[i];
        statements[i] = nullptr;
    }
}

ostream &operator<<(ostream &os, BlockNode &bn) {
    os << endl;
    indent(bn._level);
    os << "(block ";
    int length = bn.statements.size();
    for (int i = 0; i < length; ++i) {
        os << *(bn.statements[i]);
    }
    os << endl;
    indent(bn._level);
    os << "block) ";
    return os;
}

float BlockNode::interpret() {
    int length = statements.size();
    for (int i = 0; i < length; ++i) {
        statements[i]->interpret();
    }
    return 0;
}

ProgramNode::ProgramNode(int level) { _level = level; }
ProgramNode::~ProgramNode() {
    if (printDelete)
        cout << "Deleting ProgramNode" << endl;
    delete block;
    block = nullptr;
}

ostream &operator<<(ostream &os, ProgramNode &pn) {
    os << endl;
    indent(pn._level);
    os << "(program ";
    os << *(pn.block);
    os << endl;
    indent(pn._level);
    os << "program) ";
    return os;
}

float ProgramNode::interpret() { return block->interpret(); }
