#pragma once
#include<iostream>

#include<string>
using namespace std;
bool Start(string fileName);
bool Stmt(string next,ifstream& tokenFile, string space);
bool WhileStmt(string next,ifstream& tokenFile, string space);
bool CompoundStmt(string next,ifstream& tokenFile, string space);
bool StmtList(string next,ifstream& tokenFile, string space);
bool Expr(ifstream& tokenFile, string space);
bool Rvalue(string True,string False,ifstream& tokenFile, string space);
bool RelOp(string &relop,ifstream& tokenFile, string space);
bool Mag(string &addr,ifstream& tokenFile, string space);
bool RPrime(string inh,string &syn,ifstream& tokenFile, string space);
bool Term(string &addr,ifstream& tokenFile, string space);
bool SPrime(string inh,string &syn,ifstream& tokenFile, string space);
bool Factor(string &addr,ifstream& tokenFile, string space);
bool IfStmt(string next, ifstream& tokenFile, string space);
