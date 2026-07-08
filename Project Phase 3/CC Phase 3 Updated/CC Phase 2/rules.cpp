#include <fstream>
#include<iostream>
#include<string>
#include "rules.h"
#include <filesystem>
using namespace std;
const string fileEnd = "fileEnd";
const string spaceVal = "|   ";

int label = 0;
int addr = 0;
string lexVal;

string getLabel()
{
	label = label + 1;
	return "L" + to_string(label);
	
}

string getTemp()
{
	addr = addr + 1;
	return "t" + to_string(addr);
}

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
ofstream tacFile("tac_22L-6552.txt" , std::ios::out | std::ios::trunc);

bool Start(string fileName)
{
	ifstream tokenFile(fileName);
	streampos tokenPointer = tokenFile.tellg();
	cout << "|---" << "Stmt" << endl;
	bool retVal = false;
	//string next = getLabel();
	string next = " ";
	if(Stmt(tokenFile,spaceVal)==true)
	{
		retVal =true;
	}
	//tacFile << next <<" : ";
	streampos currentPos = tacFile.tellp();
	tacFile.seekp(0, std::ios::end);
	streampos endPos = tacFile.tellp();
	streamoff diff = endPos - currentPos;
	cout << "Difference in bytes: " << diff << "\n";
	tacFile.seekp(currentPos);
	for (streamoff i = 0; i < diff; ++i) {
		tacFile.put(' ');
	}
	return retVal;

}

bool Stmt(ifstream& tokenFile, string space)
{
	streampos tokenPointer = tokenFile.tellg();
	streampos tacPointer = tacFile.tellp();
	//string label = getLabel();
	cout << space + "|---" << "WhileStmt" << endl;
	
	if (WhileStmt(tokenFile, space + spaceVal) == true)
	{
		return true;
	}



	tokenFile.seekg(tokenPointer);
	tacFile.seekp(tacPointer);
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
	tacFile.seekp(tacPointer);
	cout << space + "|---" << "IfStmt" << endl;
	if (IfStmt(tokenFile, space + spaceVal) == true)
	{
		return true;
	}

	tokenFile.seekg(tokenPointer);
	tacFile.seekp(tacPointer);
	cout << space + "|---" << "CompoundStmt" << endl;
	if (CompoundStmt(tokenFile, space + spaceVal) == true)
	{
		return true;
	}

	return false; // failure for all rules in other
}

bool WhileStmt(ifstream& tokenFile, string space)
{
	string begin;
	
	if (getToken(tokenFile) == "while")
	{
		begin = getLabel();
		string end = getLabel();
		tacFile << begin << " : ";
		cout << space + "|---" << "while" << endl;
		if (getToken(tokenFile) == "(")
		{
			cout << space + "|---" << "(" << endl;
			cout << space + "|---" << "Rvalue" << endl;
			string True = getLabel();
			
			if (Rvalue(True,end,tokenFile, space + spaceVal) == true)
			{
				if (getToken(tokenFile) == ")")
				{
					cout << space + "|---" << ")" << endl;
					tacFile << True << " : ";
					cout << space + "|---" << "Stmt" << endl;
					if (Stmt(tokenFile, space + spaceVal) == true)
					{
						tacFile<<"goto " << begin << endl;
						tacFile << end << " : ";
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
bool IfStmt(ifstream& tokenFile, string space)
{
	streampos tokenPointer = tokenFile.tellg();
	streampos tacPointer = tacFile.tellp();
	
	if (getToken(tokenFile) == "Agar")
	{
		cout << space + "|---" << "Agar" << endl;
		if (getToken(tokenFile) == "(")
		{
			cout << space + "|---" << "(" << endl;
			cout << space + "|---" << "Expr" << endl;
			string True = getLabel();
			string False = getLabel();
			string end = getLabel();
			if (Rvalue(True, False, tokenFile, space + spaceVal) == true)
			{
				if (getToken(tokenFile) == ")")
				{
					cout << space + "|---" << ")" << endl;
					cout << space + "|---" << "Stmt" << endl;
					tacFile << True << " : ";
					if (Stmt( tokenFile, space + spaceVal) == true)
					{

						if (getToken(tokenFile) == "Wagarna")
						{
							tacFile << "goto " << end << endl;
							cout << space + "|---" << "Wagarna" << endl;
							cout << space + "|---" << "Stmt" << endl;
							tacFile << False << " : ";
							if (Stmt( tokenFile, space + spaceVal) == true)
							{
								tacFile << end << " : ";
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
	tacFile.seekp(tacPointer);
	if (getToken(tokenFile) == "Agar")
	{
		cout << space + "|---" << "Agar" << endl;
		if (getToken(tokenFile) == "(")
		{
			cout << space + "|---" << "(" << endl;
			cout << space + "|---" << "Expr" << endl;
			string True = getLabel();
			string end = getLabel();
			if (Rvalue(True, end, tokenFile, space + spaceVal) == true)
			{
				if (getToken(tokenFile) == ")")
				{
					cout << space + "|---" << ")" << endl;
					cout << space + "|---" << "Stmt" << endl;
					tacFile << True << " : ";
					if (Stmt( tokenFile, space + spaceVal) == true)
					{
						tacFile << end << " : ";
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

bool CompoundStmt(ifstream& tokenFile, string space)
{

	if (getToken(tokenFile) == "{")
	{
		cout << space + "|---" << "{" << endl;
		cout << space + "|---" << "StmtList" << endl;
		if (StmtList(tokenFile, space + spaceVal) == true)
		{
			if (getToken(tokenFile) == "}")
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
bool StmtList( ifstream& tokenFile, string space)
{
	streampos tokenPointer = tokenFile.tellg();
	streampos tacPointer = tacFile.tellp();
	cout << space + "|---" << "Stmt" << endl;
	if (Stmt(tokenFile, space + spaceVal) == true)
	{
		cout << space + "|---" << "StmtList" << endl;
		if (StmtList(tokenFile, space + spaceVal) == true)
		{
			return true;
		}
		else
		{
			return false; // failure for N'
		}
	}

	tokenFile.seekg(tokenPointer);
	tacFile.seekp(tacPointer);
	cout << space + "|---" << "null" << endl;
	return true;
}

bool Expr(ifstream& tokenFile, string space)
{
	streampos tokenPointer = tokenFile.tellg();
	streampos tacPointer = tacFile.tellp();
	if (getToken(tokenFile) == "identifier")
	{
		string id = lexVal;
		cout << space + "|---" << id << endl;
		if (getToken(tokenFile) == ":=")
		{
			cout << space + "|---" << ":=" << endl;
			cout << space + "|---" << "Mag" << endl;
			string addr;
			if (Mag(addr,tokenFile, space + spaceVal) == true)
			{
				tacFile << id << " = " << addr << endl;
				return true;
			}
			else
			{
				return false;
			}
		}
		else
		{
			cout << space + "|---" << "failure" << endl; // failure for :=
			return false;
		}
	}
	

	tokenFile.seekg(tokenPointer);
	tacFile.seekp(tacPointer);
	cout << space + "|---" << "null" << endl;
	return true;
	
}

bool Rvalue(string True,string False,ifstream& tokenFile, string space)
{
	cout << space + "|---" << "Mag" << endl;
	string addr1;
	string addr2;
	string relop;
	if (Mag(addr1,tokenFile, space + spaceVal) == true)
	{
		cout << space + "|---" << "RelOp" << endl;
		if (RelOp(relop,tokenFile, space + spaceVal) == true)
		{
			cout << space + "|---" << "Mag" << endl;
			if(Mag(addr2,tokenFile, space + spaceVal))
			{
				tacFile << "if " << addr1 << " " << relop << " " << addr2 << " " << "goto" << " " << True << endl;
				tacFile << "goto" << " " << False << endl;
				return true;
			}
		}
	}


	return false; // failure for Mag P’

}
bool RelOp(string &relop,ifstream& tokenFile, string space)
{
	string token = getToken(tokenFile);
	if (token == "==" || token == "<" || token == ">" || token == "<=" || token == ">=" || token == "!=" || token == "<>")
	{
		relop = token;
		cout << space + "|---" << token << endl;
		return true;
	}
	else
	{
		cout << space + "|---" << "failure" << endl;
		return false;
	}
}
bool Mag(string &magAddr,ifstream& tokenFile, string space)
{
	cout << space + "|---" << "Term" << endl;
	string termAddr;
	
	if (Term(termAddr,tokenFile, space + spaceVal) == true)
	{
		cout << space + "|---" << "RPrime" << endl;
		if (RPrime(termAddr,magAddr,tokenFile, space + spaceVal) == true)
		{
			return true;
		}
	}

	return false; // failure for the rule Term R’
}
bool RPrime(string inh,string & syn,ifstream& tokenFile, string space)
{
	streampos tokenPointer = tokenFile.tellg();
	streampos tacPointer = tacFile.tellp();

	if (getToken(tokenFile) == "+") 
	{
		cout << space + "|---" << "+" << endl;
		cout << space + "|---" << "Term" << endl;
		string termAddr;
		if (Term(termAddr,tokenFile, space + spaceVal) == true)
		{
			cout << space + "|---" << "RPrime" << endl;
			string addr = getTemp();
			tacFile << addr << " " << "=" << " " << inh << " " << "+" << " " << termAddr << endl;
			if (RPrime(addr,syn,tokenFile, space + spaceVal) == true)
			{
				return true;
			}
		}
	}

	tokenFile.seekg(tokenPointer);
	tacFile.seekp(tacPointer);
	if (getToken(tokenFile) == "-")
	{
		cout << space + "|---" << "minus -" << endl;
		cout << space + "|---" << "Term" << endl;
		string termAddr;
		if (Term(termAddr,tokenFile, space + spaceVal) == true)
		{
			cout << space + "|---" << "RPrime" << endl;
			string addr = getTemp();
			tacFile << addr << " " << "=" << " " << inh << " " << "-" << " " << termAddr << endl;
			if (RPrime(addr,syn,tokenFile, space + spaceVal) == true)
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
	tacFile.seekp(tacPointer);
	syn = inh;
	cout << space + "|---" << "null" << endl;
	return true;

}

bool Term(string &addr,ifstream& tokenFile, string space)
{
	cout << space + "|---" << "Factor" << endl;
	string factorAddr;
	if (Factor(factorAddr,tokenFile, space + spaceVal) == true)
	{
		cout << space + "|---" << "SPrime" << endl;
		string syn;
		if (SPrime(factorAddr,syn,tokenFile, space + spaceVal) == true)
		{
			addr = syn;
			return true;
		}
	}

	return false; // failure for rule  Factor S’
}

bool SPrime(string inh,string &syn,ifstream& tokenFile, string space)
{
	streampos tokenPointer = tokenFile.tellg();
	streampos tacPointer = tacFile.tellp();
	if (getToken(tokenFile) == "*")
	{
		cout << space + "|---" << "*" << endl;
		cout << space + "|---" << "Factor" << endl;
		string factorAddr;
		if (Factor(factorAddr,tokenFile, space + spaceVal) == true)
		{
			cout << space + "|---" << "SPrime" << endl;
			string addr = getTemp();
			tacFile << addr << " " << "=" << " " << inh << " " << "*" << " " << factorAddr << endl;
			if (SPrime(addr,syn,tokenFile, space + spaceVal) == true)
			{
				return true;
			}
		}
	}

	tokenFile.seekg(tokenPointer);
	tacFile.seekp(tacPointer);
	if (getToken(tokenFile) == "/")
	{
		cout << space + "|---" << "/" << endl;
		cout << space + "|---" << "Factor" << endl;
		string factorAddr;
		if (Factor(factorAddr,tokenFile, space + spaceVal) == true)
		{
			cout << space + "|---" << "SPrime" << endl;
			string addr = getTemp();
			tacFile << addr << " " << "=" << " " << inh << " " << "/" << " " << factorAddr << endl;
			if (SPrime(addr,syn,tokenFile, space + spaceVal) == true)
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
	tacFile.seekp(tacPointer);
	syn = inh;
	cout << space + "|---" << "null" << endl;
	return true;

}

bool Factor(string &addr,ifstream& tokenFile, string space)
{

	string token = getToken(tokenFile);
	if (token == "(")
	{
		cout << space + "|---" << "(" << endl;
		cout << space + "|---" << "Mag" << endl;
		if (Mag(addr,tokenFile, space + spaceVal) == true)
		{
			if (getToken(tokenFile) == ")")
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
	else if (token == "identifier" || token == "number")
	{
		cout << space + "|---" << lexVal << endl; // failure for identifier or number
		addr = lexVal;
		return true;
	}
	else
	{
		cout << space + "|---" << "failure" << endl; // failure for all rules in Factor
		return false;
	}
}





























































