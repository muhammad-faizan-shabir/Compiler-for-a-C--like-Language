#include<iostream>
#include "rules.h"
using namespace std;


void Parser()
{
	cout << "Function" << endl;
	bool success = Function("Token_22L-6552.txt");
	if(success==true)
	{
		cout << "\nCode parsed successfully!" << endl;
	}
	else
	{
		cout << "\nParsing failed!" << endl;
	}
}

int main()
{
	Parser();
	return 0;
}