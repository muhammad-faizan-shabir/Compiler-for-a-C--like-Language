#include <fstream>
#include<iostream>
#include<string>
#include "rules.h"
using namespace std;
const string fileEnd = "fileEnd";
const string spaceVal = "|   ";
string lexVal;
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
			lexVal = word2;
			return "identifier";
		}
		else if(word1=="number")
		{
			lexVal = word2;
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
				lexVal = "Marqazi";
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
			
			cout << "|---" << lexVal << endl;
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
					}
					else
					{
						cout << "|---" << "failure" << endl; // failure for )
					}
				}
			}
			else
			{
				cout << "|---" << "failure" << endl; // failure for (
			}
		}
		else
		{
			cout<<"|---" << "failure" << endl; // failure for identifier
		}
	}
	return false; // failure for rule Type identifier ( ArgList ) CompoundStmt
	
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
	}
	
	return false; // failure for rule Arg B’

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
				cout << space + "|---" << "failure" << endl; // failure for }
			}
		}
	}
	else
	{
		cout << space + "|---" << "failure" << endl; // failure for {
	}
	return false; // failure for rule { StmtList }
}


bool Arg(ifstream &tokenFile, string space)
{
	cout << space + "|---" << "Type" << endl;
	if(Type(tokenFile, space + spaceVal)==true)
	{
		
		if(getToken(tokenFile)=="identifier")
		{
			cout << space + "|---" << lexVal << endl;
			return true;
		}
		else
		{
			cout << space + "|---" << "failure" << endl; // failure for identifier
		}
	}
	
	return false; // failure for rule Type identifier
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
				return false; // failure for B'
			}
		}
		else
		{
			return false; // failure for Arg
		}
	}
	
	tokenFile.seekg(tokenPointer);
	cout << space + "|---" << "null" << endl;
	return true; // for null
}

bool StmtList(ifstream& tokenFile, string space)
{
	cout << space + "|---" << "NPrime" << endl;
	if(NPrime(tokenFile, space + spaceVal)==true)
	{
		return true;
	}
	
	return false; // failure for N'
	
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
			return false; // failure for N'
		}
	}

	tokenFile.seekg(tokenPointer);
	cout << space + "|---" << "null" << endl;
	return true;
}

bool Stmt(ifstream& tokenFile, string space)
{
	streampos tokenPointer = tokenFile.tellg();
	cout << space + "|---" << "matched_stmt" << endl;
	if(matched_stmt(tokenFile, space + spaceVal)==true)
	{
		return true;
	}
	
	tokenFile.seekg(tokenPointer);
	cout << space + "|---" << "open_stmt" << endl;
	if(open_stmt(tokenFile, space + spaceVal)==true)
	{
		return true;
	}
			
	return false; // failure for all rules in Stmt
		
	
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
						}
						else
						{
							cout << space + "|---" << "failure" << endl; // failure for Wagarna
						}
					}
				}
				else
				{
					cout << space + "|---" << "failure" << endl; // failure for )
				}
			}
		}
		else
		{
			cout << space + "|---" << "failure" << endl; // failure for (
		}
	}
	else
	{
		cout << space + "|---" << "failure" << endl;	 // failure for Agar
	}
	
	tokenFile.seekg(tokenPointer);
	cout << space + "|---" << "other" << endl;
	if (other(tokenFile, space + spaceVal) == true)
	{
		return true;
	}
	
	return false; // failure for all rules in matched_stmt
	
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
				}
				else
				{
					cout << space + "|---" << "failure" << endl; // failure for )
				}
			}
		}
		else
		{
			cout << space + "|---" << "failure" << endl; // failure for (
		}
	}
	else
	{
		cout << space + "|---" << "failure" << endl; // failure for Agar
	}

	return false; // failure for Agar ( Expr) Z
}


bool Expr(ifstream& tokenFile, string space)
{
	streampos tokenPointer = tokenFile.tellg();
	if(getToken(tokenFile)=="identifier")
	{
		cout << space + "|---" << lexVal << endl;
		if(getToken(tokenFile)==":=")
		{
			cout << space + "|---" << ":=" << endl;
			cout << space + "|---" << "Expr" << endl;
			if(Expr(tokenFile, space + spaceVal)==true)
			{
				return true;
			}
		}
		else
		{
			cout << space + "|---" << "failure" << endl; // failure for :=
		}
	}
	else
	{
		cout << space + "|---" << "failure" << endl; // failure for identifier
	}
	
	tokenFile.seekg(tokenPointer);
	cout << space + "|---" << "Rvalue" << endl;
	if (Rvalue(tokenFile, space + spaceVal) == true)
	{
		return true;
	}
	
	return false; // failure for all rules in Expr
}

bool other(ifstream& tokenFile, string space)
{
	streampos tokenPointer = tokenFile.tellg();
	cout << space + "|---" << "ForStmt" << endl;
	if(ForStmt(tokenFile, space + spaceVal)==true)
	{
		return true;
	}
	
	tokenFile.seekg(tokenPointer);
	cout << space + "|---" << "WhileStmt" << endl;
	if (WhileStmt(tokenFile, space + spaceVal) == true)
	{
		return true;
	}
	
	tokenFile.seekg(tokenPointer);
	cout << space + "|---" << "Expr" << endl;
	if (Expr(tokenFile, space + spaceVal) == true)
	{
		if (getToken(tokenFile) == "::")
		{
			cout << space + "|---" << "::" << endl;
			return true;
		}
		else
		{
			cout << space + "|---" << "failure" << endl; // failure for ::
		}
	}
	
	tokenFile.seekg(tokenPointer);
	cout << space + "|---" << "CompoundStmt" << endl;
	if (CompoundStmt(tokenFile, space + spaceVal) == true)
	{
		return true;
	}
	
	tokenFile.seekg(tokenPointer);
	cout << space + "|---" << "Declaration" << endl;
	if (Declaration(tokenFile, space + spaceVal) == true)
	{
		return true;
	}
	
	tokenFile.seekg(tokenPointer);
	if (getToken(tokenFile) == "::")
	{
		cout << space + "|---" << "::" << endl;
		return true;
	}
	else
	{
		cout << space + "|---" << "failure" << endl; // failure for ::
	}

	return false; // failure for all rules in other
}


bool Z(ifstream& tokenFile, string space)
{
	streampos tokenPointer = tokenFile.tellg();
	cout << space + "|---" << "Stmt" << endl;
	if(Stmt(tokenFile, space + spaceVal)==true)
	{
		return true;
	}
	
	tokenFile.seekg(tokenPointer);
	cout << space + "|---" << "matched_stmt" << endl;
	if (matched_stmt(tokenFile, space + spaceVal) == true)
	{
		if (getToken(tokenFile) == "Wagarna")
		{
			cout << space + "|---" << "Wagarna" << endl;
			cout << space + "|---" << "open_stmt" << endl;
			if (open_stmt(tokenFile, space + spaceVal) == true)
			{
				return true;
			}
		}
		else
		{
			cout << space + "|---" << "failure" << endl; // failure for Wagarna
		}
	}
	
	return false; // failure for all rules in Z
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
	}
	
		
	return false; // failure for Mag P’
	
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
								}
								else
								{
									cout << space + "|---" << "failure" << endl; // failure for )
								}
							}
						}
						else
						{
							cout << space + "|---" << "failure" << endl; // failure for ::
						}
					}
				}
				else
				{
					cout << space + "|---" << "failure" << endl; // failure for ::
				}
			}
		}
		else
		{
			cout << space + "|---" << "failure" << endl; // failure for (
		}
	}
	else
	{
		cout << space + "|---" << "failure" << endl; // failure for for
	}
	return false; // failure for for ( Expr :: OptExpr :: OptExpr ) Stmt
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
				}
				else
				{
					cout << space + "|---" << "failure" << endl; // failure for )
				}
			}
		}
		else
		{
			cout << space + "|---" << "failure" << endl; // failure for (
		}
	}
	else
	{
		cout << space + "|---" << "failure" << endl; // failure for while
	}

	return false; // while ( Expr ) Stmt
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
				cout << space + "|---" << "failure" << endl; // failure for ::
			}
		}
	}
	
	return false; // failure for rule Type IdentList ::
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
	}
	
	return false; // failure for the rule Term R’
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
				return false; // failure for P'
			}
		}
		else
		{
			return false; // failure for Mag
		}
	}
	
	tokenFile.seekg(tokenPointer);
	cout << space + "|---" << "null" << endl;
	return true;
	
}

bool OptExpr(ifstream& tokenFile, string space)
{
	streampos tokenPointer = tokenFile.tellg();
	cout << space + "|---" << "Expr" << endl;
	if(Expr(tokenFile, space + spaceVal)==true)
	{
		return true;
	}
	
	tokenFile.seekg(tokenPointer);
	cout << space + "|---" << "null" << endl;
	return true;
	
}

bool IdentList(ifstream& tokenFile, string space)
{
	if(getToken(tokenFile)=="identifier")
	{
		cout << space + "|---" << lexVal << endl;
		cout << space + "|---" << "W" << endl;
		if(W(tokenFile, space + spaceVal)==true)
		{
			return true;
		}
	}
	else
	{
		cout << space + "|---" << "failure" << endl; // failure for identifier
	}
	return false; // failure for rule identifier W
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
	}
	
	return false; // failure for rule  Factor S’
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
		}
	}
	
	tokenFile.seekg(tokenPointer);
	if (getToken(tokenFile) == "-")
	{
		cout << space + "|---" << "minus -" << endl;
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
				return false; // failure for R'
			}
		}
		else
		{
			return false; // failure for Term
		}
	}
	
	tokenFile.seekg(tokenPointer);
	cout << space + "|---" << "null" << endl;
	return true;
	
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
			return false; // failure for IdentList
		}
	}

	tokenFile.seekg(tokenPointer);
	cout << space + "|---" << "null" << endl;
	return true;
	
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
				cout << space + "|---" << "failure" << endl; // failure for )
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
		cout << space + "|---" << lexVal << endl; // failure for identifier or number
		return true;
	}
	else
	{
		cout << space + "|---" << "failure" << endl; // failure for all rules in Factor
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
		}
	}
	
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
	
	tokenFile.seekg(tokenPointer);
	cout << space + "|---" << "null" << endl;
	return true;
	
}
