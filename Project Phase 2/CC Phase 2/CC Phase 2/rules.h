#pragma once
#include<iostream>

#include<string>
using namespace std;
bool Function(string fileName);
bool ArgList(ifstream& tokenFile, string space);
bool BPrime(ifstream& tokenFile, string space);
bool Arg(ifstream& tokenFile, string space);
bool Declaration(ifstream& tokenFile, string space);
bool Type(ifstream &tokenFile, string space);
bool IdentList(ifstream& tokenFile, string space);
bool W(ifstream& tokenFile, string space);
bool Stmt(ifstream& tokenFile, string space);
bool matched_stmt(ifstream& tokenFile, string space);
bool other(ifstream& tokenFile, string space);
bool open_stmt(ifstream& tokenFile, string space);
bool Z(ifstream& tokenFile, string space);
bool ForStmt(ifstream& tokenFile, string space);
bool OptExpr(ifstream& tokenFile, string space);
bool WhileStmt(ifstream& tokenFile, string space);
bool CompoundStmt(ifstream& tokenFile, string space);
bool StmtList(ifstream& tokenFile, string space);
bool NPrime(ifstream& tokenFile, string space);
bool Expr(ifstream& tokenFile, string space);
bool Rvalue(ifstream& tokenFile, string space);
bool PPrime(ifstream& tokenFile, string space);
bool Compare(ifstream& tokenFile, string space);
bool Mag(ifstream& tokenFile, string space);
bool RPrime(ifstream& tokenFile, string space);
bool Term(ifstream& tokenFile, string space);
bool SPrime(ifstream& tokenFile, string space);
bool Factor(ifstream& tokenFile, string space);
