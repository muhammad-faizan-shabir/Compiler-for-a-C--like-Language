#include <fstream>
#include<iostream>
#include<string>
#include "rules.h"
using namespace std;
const string fileEnd = "fileEnd";
const string spaceVal = "|   ";

string getToken(ifstream &tokenFile)
{
	if(tokenFile.eof())
	{
		return fileEnd;
	}
	else
	{
		string line;
		getline(tokenFile, line);
		line = line.substr(1, line.size() - 2);  // remove '<' and '>'
		size_t commaPos = line.find(',');
		string word1 = line.substr(0, commaPos);
		string word2 = line.substr(commaPos + 1);

		// Trim leading/trailing whitespace
		word1.erase(0, word1.find_first_not_of(" \t"));
		word1.erase(word1.find_last_not_of(" \t") + 1);
		word2.erase(0, word2.find_first_not_of(" \t"));
		word2.erase(word2.find_last_not_of(" \t") + 1);

		if(word1=="identifier")
		{
			return "identifier";
		}
		else if(word1=="number")
		{
			return "number";
		}
		else if(word1=="punctuation")
		{
			return word2;
		}
		else if(word1=="operator")
		{
			return word2;
		}
		else if(word1=="keyword")
		{
			if(word2=="Marqazi")
			{
				return "identifier";
			}
			else
			{
				return word2;
			}
		}
		else
		{
			word1;
		}


	}
}

bool Function(string fileName)
{
	ifstream tokenFile(fileName); 
	streampos tokenPointer = tokenFile.tellg();
	cout << "|---" << "Type" << endl;
	if (Type(tokenFile,spaceVal) == true)
	{
		if(getToken(tokenFile)=="identifier")
		{
			cout << "|---" << "identifier" << endl;
			if(getToken(tokenFile)=="(")
			{
				cout << "|---" << "(" << endl;
				cout << "|---" << "ArgList" << endl;
				if(ArgList(tokenFile,spaceVal)==true)
				{
					
					if(getToken(tokenFile)==")")
					{
						cout << "|---" << ")" << endl;
						cout << "|---" << "CompoundStmt" << endl;
						if(CompoundStmt(tokenFile,spaceVal)==true)
						{
							
							return true;
						}
						else
						{
							return false;
						}
					}
					else
					{
						cout << "|---" << "failure" << endl;
						return false;
					}
				}
				else
				{
					return false;
				}
			}
			else
			{
				cout << "|---" << "failure" << endl;
				return false;
			}
		}
		else
		{
			cout<<"|---" << "failure" << endl;
			return false;
		}
	}
	else
	{
		return false;
	}
	
}

bool Type(ifstream& tokenFile, string space)
{
	string token = getToken(tokenFile);
	if(token=="Adadi" || token=="Ashriya" || token=="Harf" || token=="Matn" || token=="Mantiqi")
	{
		cout << space+"|---" << token << endl;
		return true;
	}
	else
	{
		cout << space+"|---" << "failure" << endl;
		return false;
	}
}

bool ArgList(ifstream& tokenFile, string space)
{
	cout << space + "|---" << "Arg" << endl;
	if(Arg(tokenFile,space+spaceVal)==true)
	{
		cout << space + "|---" << "BPrime" << endl;
		if(BPrime(tokenFile, space + spaceVal)==true)
		{
			return true;
		}
		else
		{
			return false;
		}
	}
	else
	{
		return false;
	}
}

bool CompoundStmt(ifstream& tokenFile, string space)
{
	
	if(getToken(tokenFile)=="{")
	{
		cout << space + "|---" << "{" << endl;
		cout << space + "|---" << "StmtList" << endl;
		if(StmtList(tokenFile, space + spaceVal)==true)
		{
			if(getToken(tokenFile)=="}")
			{
				cout << space + "|---" << "}" << endl;
				return true;
			}
			else
			{
				cout << space + "|---" << "failure" << endl;
				return false;
			}
		}
		else
		{
			return false;
		}
	}
	else
	{
		cout << space + "|---" << "failure" << endl;
		return false;
	}
}


bool Arg(ifstream &tokenFile, string space)
{
	cout << space + "|---" << "Type" << endl;
	if(Type(tokenFile, space + spaceVal)==true)
	{
		
		if(getToken(tokenFile)=="identifier")
		{
			cout << space + "|---" << "identifier" << endl;
			return true;
		}
		else
		{
			cout << space + "|---" << "failure" << endl;
			return false;
		}
	}
	else
	{
		return false;
	}
}

bool BPrime(ifstream& tokenFile, string space)
{
	streampos tokenPointer = tokenFile.tellg();
	
	if(getToken(tokenFile)==",")
	{
		cout << space + "|---" << "," << endl;
		cout << space + "|---" << "Arg" << endl;
		if(Arg(tokenFile, space + spaceVal)==true)
		{
			cout << space + "|---" << "BPrime" << endl;
			if(BPrime(tokenFile, space + spaceVal)==true)
			{
				return true;
			}
			else
			{
				return false;
			}
		}
		else
		{
			return false;
		}
	}
	else
	{
		tokenFile.seekg(tokenPointer);
		cout << space + "|---" << "null" << endl;
		return true;
	}
}

bool StmtList(ifstream& tokenFile, string space)
{
	cout << space + "|---" << "NPrime" << endl;
	if(NPrime(tokenFile, space + spaceVal)==true)
	{
		return true;
	}
	else
	{
		return false;
	}
}


bool NPrime(ifstream& tokenFile, string space)
{
	streampos tokenPointer = tokenFile.tellg();
	cout << space + "|---" << "Stmt" << endl;
	if(Stmt(tokenFile, space + spaceVal)==true)
	{
		cout << space + "|---" << "NPrime" << endl;
		if(NPrime(tokenFile, space + spaceVal)==true)
		{
			return true;
		}
		else
		{
			return false;
		}
	}
	else
	{
		tokenFile.seekg(tokenPointer);
		cout << space + "|---" << "null" << endl;
		return true;
	}
}

bool Stmt(ifstream& tokenFile, string space)
{
	streampos tokenPointer = tokenFile.tellg();
	cout << space + "|---" << "matched_stmt" << endl;
	if(matched_stmt(tokenFile, space + spaceVal)==true)
	{
		return true;
	}
	else
	{
		tokenFile.seekg(tokenPointer);
		cout << space + "|---" << "open_stmt" << endl;
		if(open_stmt(tokenFile, space + spaceVal)==true)
		{
			return true;
		}
		else
		{
			return false;
		}
	}
}

bool matched_stmt(ifstream& tokenFile, string space)
{
	streampos tokenPointer = tokenFile.tellg();
	
	if(getToken(tokenFile)=="Agar")
	{
		cout << space + "|---" << "Agar" << endl;
		if(getToken(tokenFile)=="(")
		{
			cout << space + "|---" << "(" << endl;
			cout << space + "|---" << "Expr" << endl;
			if(Expr(tokenFile, space + spaceVal)==true)
			{
				if(getToken(tokenFile)==")")
				{
					cout << space + "|---" << ")" << endl;
					cout << space + "|---" << "matched_stmt" << endl;
					if(matched_stmt(tokenFile, space + spaceVal)==true)
					{
						if(getToken(tokenFile)=="Wagarna")
						{
							cout << space + "|---" << "Wagarna" << endl;
							cout << space + "|---" << "matched_stmt" << endl;
							if(matched_stmt(tokenFile, space + spaceVal)==true)
							{
								return true;
							}
							else
							{
								return false;
							}
						}
						else
						{
							cout << space + "|---" << "failure" << endl;
							return false;
						}
					}
					else
					{
						return false;
					}
				}
				else
				{
					cout << space + "|---" << "failure" << endl;
					return false;
				}
			}
			else
			{
				return false;
			}
		}
		else
		{
			cout << space + "|---" << "failure" << endl;
			return false;
		}
	}
	else
	{
		cout << space + "|---" << "failure" << endl;
		tokenFile.seekg(tokenPointer);
		cout << space + "|---" << "other" << endl;
		if(other(tokenFile, space + spaceVal)==true)
		{
			return true;
		}
		else
		{
			return false;
		}
	}
}

bool open_stmt(ifstream& tokenFile, string space)
{
	if(getToken(tokenFile)=="Agar")
	{
		cout << space + "|---" << "Agar" << endl;
		if(getToken(tokenFile)=="(")
		{
			cout << space + "|---" << "(" << endl;
			cout << space + "|---" << "Expr" << endl;
			if(Expr(tokenFile, space + spaceVal)==true)
			{
				if(getToken(tokenFile)==")")
				{
					cout << space + "|---" << ")" << endl;
					cout << space + "|---" << "Z" << endl;
					if(Z(tokenFile, space + spaceVal)==true)
					{
						return true;
					}
					else
					{
						return false;
					}
				}
				else
				{
					cout << space + "|---" << "failure" << endl;
					return false;
				}
			}
			else
			{
				return false;
			}
		}
		else
		{
			cout << space + "|---" << "failure" << endl;
			return false;
		}
	}
	else
	{
		cout << space + "|---" << "failure" << endl;
		return false;
	}
}


bool Expr(ifstream& tokenFile, string space)
{
	streampos tokenPointer = tokenFile.tellg();
	if(getToken(tokenFile)=="identifier")
	{
		cout << space + "|---" << "identifier" << endl;
		if(getToken(tokenFile)==":=")
		{
			cout << space + "|---" << ":=" << endl;
			cout << space + "|---" << "Expr" << endl;
			if(Expr(tokenFile, space + spaceVal)==true)
			{
				return true;
			}
			else
			{
				return false;
			}
		}
		else
		{
			cout << space + "|---" << "failure" << endl;
			return false;
		}
	}
	else
	{
		cout << space + "|---" << "failure" << endl;
		tokenFile.seekg(tokenPointer);
		cout << space + "|---" << "Rvalue" << endl;
		if(Rvalue(tokenFile, space + spaceVal)==true)
		{
			return true;
		}
		else
		{
			return false;
		}
	}
}

bool other(ifstream& tokenFile, string space)
{
	streampos tokenPointer = tokenFile.tellg();
	cout << space + "|---" << "ForStmt" << endl;
	if(ForStmt(tokenFile, space + spaceVal)==true)
	{
		return true;
	}
	else
	{
		tokenFile.seekg(tokenPointer);
		cout << space + "|---" << "WhileStmt" << endl;
		if(WhileStmt(tokenFile, space + spaceVal)==true)
		{
			return true;
		}
		else
		{
			tokenFile.seekg(tokenPointer);
			cout << space + "|---" << "Expr" << endl;
			if(Expr(tokenFile, space + spaceVal)==true)
			{
				if(getToken(tokenFile)=="::")
				{
					cout << space + "|---" << "::" << endl;
					return true;
				}
				else
				{
					cout << space + "|---" << "failure" << endl;
					return false;
				}
			}
			else
			{
				tokenFile.seekg(tokenPointer);
				cout << space + "|---" << "CompoundStmt" << endl;
				if(CompoundStmt(tokenFile, space + spaceVal)==true)
				{
					return true;
				}
				else
				{
					tokenFile.seekg(tokenPointer);
					cout << space + "|---" << "Declaration" << endl;
					if(Declaration(tokenFile, space + spaceVal)==true)
					{
						return true;
					}
					else
					{
						tokenFile.seekg(tokenPointer);
						if(getToken(tokenFile)=="::")
						{
							cout << space + "|---" << "::" << endl;
							return true;
						}
						else
						{
							cout << space + "|---" << "failure" << endl;
							return false;
						}
					}
				}
			}
		}
	}
}


bool Z(ifstream& tokenFile, string space)
{
	streampos tokenPointer = tokenFile.tellg();
	cout << space + "|---" << "Stmt" << endl;
	if(Stmt(tokenFile, space + spaceVal)==true)
	{
		return true;
	}
	else
	{
		tokenFile.seekg(tokenPointer);
		cout << space + "|---" << "matched_stmt" << endl;
		if(matched_stmt(tokenFile, space + spaceVal)==true)
		{
			if(getToken(tokenFile)=="Wagarna")
			{
				cout << space + "|---" << "Wagarna" << endl;
				cout << space + "|---" << "open_stmt" << endl;
				if(open_stmt(tokenFile, space + spaceVal)==true)
				{
					return true;
				}
				else
				{
					return false;
				}
			}
			else
			{
				cout << space + "|---" << "failure" << endl;
				return false;
			}
		}
		else
		{
			return false;
		}
	}
}

bool Rvalue(ifstream& tokenFile, string space)
{
	cout << space + "|---" << "Mag" << endl;
	if(Mag(tokenFile, space + spaceVal)==true)
	{
		cout << space + "|---" << "PPrime" << endl;
		if(PPrime(tokenFile, space + spaceVal)==true)
		{
			return true;
		}
		else
		{
			return false;
		}
	}
	else
	{
		return false;
	}
}

bool ForStmt(ifstream& tokenFile, string space)
{
	if (getToken(tokenFile) == "for")
	{
		cout << space + "|---" << "for" << endl;
		if (getToken(tokenFile) == "(")
		{
			cout << space + "|---" << "(" << endl;
			cout << space + "|---" << "Expr" << endl;
			if(Expr(tokenFile, space + spaceVal)==true)
			{
				if(getToken(tokenFile)=="::")
				{
					cout << space + "|---" << "::" << endl;
					cout << space + "|---" << "OptExpr" << endl;
					if(OptExpr(tokenFile, space + spaceVal)==true)
					{
						if(getToken(tokenFile)=="::")
						{
							cout << space + "|---" << "::" << endl;
							cout << space + "|---" << "OptExpr" << endl;
							if(OptExpr(tokenFile, space + spaceVal)==true)
							{
								if(getToken(tokenFile)==")")
								{
									cout << space + "|---" << ")" << endl;
									cout << space + "|---" << "Stmt" << endl;
									if(Stmt(tokenFile, space + spaceVal)==true)
									{
										return true;
									}
									else
									{
										return false;
									}
								}
								else
								{
									cout << space + "|---" << "failure" << endl;
									return false;
								}
							}
							else
							{
								return false;
							}
						}
						else
						{
							cout << space + "|---" << "failure" << endl;
							return false;
						}
					}
					else
					{
						return false;
					}
				}
				else
				{
					cout << space + "|---" << "failure" << endl;
					return false;
				}
			}
			else
			{
				return false;
			}
		}
		else
		{
			cout << space + "|---" << "failure" << endl;
			return false;
		}
	}
	else
	{
		cout << space + "|---" << "failure" << endl;
		return false;
	}
}


bool WhileStmt(ifstream& tokenFile, string space)
{
	if(getToken(tokenFile)=="while")
	{
		cout << space + "|---" << "while" << endl;
		if(getToken(tokenFile)=="(")
		{
			cout << space + "|---" << "(" << endl;
			cout << space + "|---" << "Expr" << endl;
			if(Expr(tokenFile, space + spaceVal)==true)
			{
				if(getToken(tokenFile)==")")
				{
					cout << space + "|---" << ")" << endl;
					cout << space + "|---" << "Stmt" << endl;
					if(Stmt(tokenFile, space + spaceVal)==true)
					{
						return true;
					}
					else
					{
						return false;
					}
				}
				else
				{
					cout << space + "|---" << "failure" << endl;
					return false;
				}
			}
			else
			{
				return false;
			}
		}
		else
		{
			cout << space + "|---" << "failure" << endl;
			return false;
		}
	}
	else
	{
		cout << space + "|---" << "failure" << endl;
		return false;
	}
}


bool Declaration(ifstream& tokenFile, string space)
{
	cout << space + "|---" << "Type" << endl;
	if(Type(tokenFile, space + spaceVal)==true)
	{
		cout << space + "|---" << "IdentList" << endl;
		if(IdentList(tokenFile, space + spaceVal)==true)
		{
			if(getToken(tokenFile)=="::")
			{
				cout << space + "|---" << "::" << endl;
				return true;
			}
			else
			{
				cout << space + "|---" << "failure" << endl;
				return false;
			}
		}
		else
		{
			return false;
		}
	}
	else
	{
		return false;
	}
}

bool Mag(ifstream& tokenFile, string space)
{
	cout << space + "|---" << "Term" << endl;
	if(Term(tokenFile, space + spaceVal)==true)
	{
		cout << space + "|---" << "RPrime" << endl;
		if(RPrime(tokenFile, space + spaceVal)==true)
		{
			return true;
		}
		else
		{
			return false;
		}
	}
	else
	{
		return false;
	}
}

bool PPrime(ifstream& tokenFile, string space)
{
	streampos tokenPointer = tokenFile.tellg();
	cout << space + "|---" << "Compare" << endl;
	if(Compare(tokenFile, space + spaceVal)==true)
	{
		cout << space + "|---" << "Mag" << endl;
		if(Mag(tokenFile, space + spaceVal)==true)
		{
			cout << space + "|---" << "PPrime" << endl;
			if(PPrime(tokenFile, space + spaceVal)==true)
			{
				return true;
			}
			else
			{
				return false;
			}
		}
		else
		{
			return false;
		}
	}
	else
	{
		tokenFile.seekg(tokenPointer);
		cout << space + "|---" << "null" << endl;
		return true;
	}
}

bool OptExpr(ifstream& tokenFile, string space)
{
	streampos tokenPointer = tokenFile.tellg();
	cout << space + "|---" << "Expr" << endl;
	if(Expr(tokenFile, space + spaceVal)==true)
	{
		return true;
	}
	else
	{
		tokenFile.seekg(tokenPointer);
		cout << space + "|---" << "null" << endl;
		return true;
	}
}

bool IdentList(ifstream& tokenFile, string space)
{
	if(getToken(tokenFile)=="identifier")
	{
		cout << space + "|---" << "identifier" << endl;
		cout << space + "|---" << "W" << endl;
		if(W(tokenFile, space + spaceVal)==true)
		{
			return true;
		}
		else
		{
			return false;
		}
	}
	else
	{
		cout << space + "|---" << "failure" << endl;
		return false;
	}
}


bool Term(ifstream& tokenFile, string space)
{
	cout << space + "|---" << "Factor" << endl;
	if(Factor(tokenFile, space + spaceVal)==true)
	{
		cout << space + "|---" << "SPrime" << endl;
		if(SPrime(tokenFile, space + spaceVal)==true)
		{
			return true;
		}
		else
		{
			return false;
		}
	}
	else
	{
		return false;
	}
}


bool RPrime(ifstream& tokenFile, string space)
{
	streampos tokenPointer = tokenFile.tellg();
	
	if(getToken(tokenFile)=="+")
	{
		cout << space + "|---" << "+" << endl;
		cout << space + "|---" << "Term" << endl;
		if(Term(tokenFile, space + spaceVal)==true)
		{
			cout << space + "|---" << "RPrime" << endl;
			if(RPrime(tokenFile, space + spaceVal)==true)
			{
				return true;
			}
			else
			{
				return false;
			}
		}
		else
		{
			return false;
		}
	}
	else
	{
		tokenFile.seekg(tokenPointer);
		if(getToken(tokenFile)=="-")
		{
			cout << space + "|---" << "-" << endl;
			cout << space + "|---" << "Term" << endl;
			if (Term(tokenFile, space + spaceVal) == true)
			{
				cout << space + "|---" << "RPrime" << endl;
				if (RPrime(tokenFile, space + spaceVal) == true)
				{
					return true;
				}
				else
				{
					return false;
				}
			}
			else
			{
				return false;
			}
		}
		else
		{
			tokenFile.seekg(tokenPointer);
			cout << space + "|---" << "null" << endl;
			return true;
		}
	}
}


bool Compare(ifstream& tokenFile, string space)
{
	string token = getToken(tokenFile);
	if(token=="==" || token=="<" || token==">" || token=="<=" || token==">=" || token=="!=" || token=="<>")
	{
		cout << space + "|---" << token << endl;
		return true;
	}
	else
	{
		cout << space + "|---" << "failure" << endl;
		return false;
	}
}

bool W(ifstream& tokenFile, string space)
{
	streampos tokenPointer = tokenFile.tellg();
	if(getToken(tokenFile)==",")
	{
		cout << space + "|---" << "," << endl;
		cout << space + "|---" << "IdentList" << endl;
		if(IdentList(tokenFile, space + spaceVal)==true)
		{
			return true;
		}
		else
		{
			return false;
		}
	}
	else
	{
		tokenFile.seekg(tokenPointer);
		cout << space + "|---" << "null" << endl;
		return true;
	}
}


bool Factor(ifstream& tokenFile, string space)
{

	string token = getToken(tokenFile);
	if(token=="(")
	{
		cout << space + "|---" << "(" << endl;
		cout << space + "|---" << "Expr" << endl;
		if(Expr(tokenFile, space + spaceVal)==true)
		{
			if(getToken(tokenFile)==")")
			{
				cout << space + "|---" << ")" << endl;
				return true;
			}
			else
			{
				cout << space + "|---" << "failure" << endl;
				return false;
			}
		}
		else
		{
			return false;
		}
	}
	else if(token=="identifier" || token=="number")
	{
		cout << space + "|---" << token << endl;
		return true;
	}
	else
	{
		cout << space + "|---" << "failure" << endl;
		return false;
	}
}

bool SPrime(ifstream& tokenFile, string space)
{
	streampos tokenPointer = tokenFile.tellg();
	if(getToken(tokenFile)=="*")
	{
		cout << space + "|---" << "*" << endl;
		cout << space + "|---" << "Factor" << endl;
		if (Factor(tokenFile, space + spaceVal) == true)
		{
			cout << space + "|---" << "SPrime" << endl;
			if (SPrime(tokenFile, space + spaceVal) == true)
			{
				return true;
			}
			else
			{
				return false;
			}
		}
		else
		{
			return false;
		}
	}
	else
	{
		tokenFile.seekg(tokenPointer);
		if (getToken(tokenFile) == "/")
		{
			cout << space + "|---" << "/" << endl;
			cout << space + "|---" << "Factor" << endl;
			if (Factor(tokenFile, space + spaceVal) == true)
			{
				cout << space + "|---" << "SPrime" << endl;
				if (SPrime(tokenFile, space + spaceVal) == true)
				{
					return true;
				}
				else
				{
					return false;
				}
			}
			else
			{
				return false;
			}
		}
		else
		{
			tokenFile.seekg(tokenPointer);
			cout << space + "|---" << "null" << endl;
			return true;
		}
	}
}
