#pragma once
#include<iostream>

#include<string>
using namespace std;
bool Start(string fileName);
bool Stmt(ifstream& tokenFile, string space);
bool WhileStmt(ifstream& tokenFile, string space);
bool CompoundStmt(ifstream& tokenFile, string space);
bool StmtList(ifstream& tokenFile, string space);
bool Expr(ifstream& tokenFile, string space);
bool Rvalue(string True,string False,ifstream& tokenFile, string space);
bool RelOp(string &relop,ifstream& tokenFile, string space);
bool Mag(string &addr,ifstream& tokenFile, string space);
bool RPrime(string inh,string &syn,ifstream& tokenFile, string space);
bool Term(string &addr,ifstream& tokenFile, string space);
bool SPrime(string inh,string &syn,ifstream& tokenFile, string space);
bool Factor(string &addr,ifstream& tokenFile, string space);
bool IfStmt( ifstream& tokenFile, string space);
