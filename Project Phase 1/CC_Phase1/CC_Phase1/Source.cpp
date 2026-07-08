#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
using namespace std;

std::vector<std::vector<int>> T;
std::vector<std::vector<int>> Adv;
int statusIndex;
bool fileEnd = false;
int stopPoint;
int symbolTableLine = 1;
int literalTableLine = 1;

void loadTransitionTable() {
    // Open the CSV file
    std::ifstream file("T.csv");
    if (!file.is_open()) {
        std::cerr << "Error transition table file!" << std::endl;
        return ;
    }

    // Read the file line by line
    std::string line;
    while (std::getline(file, line)) {
        std::vector<int> row;
        std::stringstream ss(line);
        std::string cell;
        while (std::getline(ss, cell, ',')) {
            if (cell.empty()) {
                // Handle empty cells explicitly
                //std::cout << "Warning: Empty cell found. Using default value 0." << std::endl;
                row.push_back(0); // Default value for empty cells
            }
            else {
                try {
                    // Convert cell to integer
                    row.push_back(std::stoi(cell));
                }
                catch (const std::invalid_argument& e) {
                    // Handle non-integer values
                    //std::cout << "Warning: Invalid integer value found: " << cell << ". Using default value 0." << std::endl;
                    row.push_back(0); // Default value for invalid cells
                }
            }
        }
        T.push_back(row);
    }

    // Print the 2D array
    std::cout << "Data read from CSV file:" << std::endl;
    for (const auto& row : T) {
        std::cout << "size: " << row.size() << " ";
        for (const auto& cell : row) {
            std::cout << cell << " ";
        }
        std::cout << std::endl;
    }
    statusIndex = T[0].size()-1;
}

void loadAdvanceTable() {
    // Open the CSV file
    std::ifstream file("Adv.csv");
    if (!file.is_open()) {
        std::cerr << "Error advance table file file!" << std::endl;
        return;
    }

    // Read the file line by line
    std::string line;
    while (std::getline(file, line)) {
        std::vector<int> row;
        std::stringstream ss(line);
        std::string cell;
        while (std::getline(ss, cell, ',')) {
            if (cell.empty()) {
                // Handle empty cells explicitly
                //std::cout << "Warning: Empty cell found. Using default value 0." << std::endl;
                row.push_back(0); // Default value for empty cells
            }
            else {
                try {
                    // Convert cell to integer
                    row.push_back(std::stoi(cell));
                }
                catch (const std::invalid_argument& e) {
                    // Handle non-integer values
                    //std::cout << "Warning: Invalid integer value found: " << cell << ". Using default value 0." << std::endl;
                    row.push_back(0); // Default value for invalid cells
                }
            }
        }
        Adv.push_back(row);
    }

    // Print the 2D array
    std::cout << "Data read from CSV file:" << std::endl;
    for (const auto& row : Adv) {
        std::cout<< "size: " << row.size()<<" ";
        for (const auto& cell : row) {
            std::cout << cell << " ";
        }
        std::cout << std::endl;
    }
}

void loadBuffer(char * IB, ifstream& file)
{
    file.read(IB, 25);
    int bytesRead = file.gcount();
    if(file.eof())
    {
        fileEnd = true;
        stopPoint = bytesRead;
    }
}

char getNextch(char * IB1,char* IB2,int &lexemBegin,int &forward,char & lexemeBeginWhere,char& forwardWhere, ifstream& file)
{
    char ch;
    if(forward==25)
    {
        forward = 0;
        if(forwardWhere=='1')
        {
            forwardWhere = '2';
            loadBuffer(IB2, file);
            ch= IB2[forward];

        }
        else
        {
            forwardWhere = '1';
            loadBuffer(IB1, file);
            ch= IB1[forward];
        }
        
    }
    else
    {
        if(forwardWhere=='1')
        {
            ch= IB1[forward];
        }
        else
        {
            ch= IB2[forward];
        }
    }
    forward++;
    return ch;
}

string getLexeme(char* IB1, char* IB2,int &lexemeBegin,int &forward, char& lexemeBeginWhere, char& forwardWhere,int &state)
{
    string lexeme = "";
    if(lexemeBeginWhere=='1')
    {
        if(forwardWhere=='1')
        {
            while(lexemeBegin<forward-1)
            {
                lexeme += IB1[lexemeBegin];
                lexemeBegin++;
            }
        }
        else
        {
            while (lexemeBegin < 25)
            {
                lexeme += IB1[lexemeBegin];
                lexemeBegin++;
            }
            lexemeBegin = 0;
            while (lexemeBegin < forward-1)
            {
                lexeme += IB2[lexemeBegin];
                lexemeBegin++;
            }
            lexemeBeginWhere = '2';

        }
    }
    else
    {
        if(forwardWhere == '1')
        {
            while (lexemeBegin < 25)
            {
                lexeme += IB2[lexemeBegin];
                lexemeBegin++;
            }
            lexemeBegin = 0;
            while (lexemeBegin < forward-1)
            {
                lexeme += IB1[lexemeBegin];
                lexemeBegin++;
            }
            lexemeBeginWhere = '1';
        }
        else
        {
            while (lexemeBegin < forward-1)
            {
                lexeme += IB2[lexemeBegin];
                lexemeBegin++;
            }
        }
    }
    state = 0;
    return lexeme;
}

int mapper(char ch)
{
    int mapping;
    if(ch=='E')
    {
        mapping = 0;
    }
    else if(ch=='e')
    {
        mapping = 1;
    }
    else if (ch == '_')
    {
        mapping = 2;
    }
    else if ((ch >='a' && ch<='z') ||(ch>='A' && ch<='Z'))
    {
        mapping = 3;
    }
    else if (ch >= '0' && ch<='9')
    {
        mapping = 4;
    }
    else if (ch == '-')
    {
        mapping = 5;
    }
    else if (ch == '+')
    {
        mapping = 6;
    }
    else if (ch == '=')
    {
        mapping = 7;
    }
    else if (ch == '.')
    {
        mapping = 8;
    }
    else if (ch == '[')
    {
        mapping = 9;
    }
    else if (ch == ']')
    {
        mapping = 10;
    }
    else if (ch == '{')
    {
        mapping = 11;
    }
    else if (ch == '}')
    {
        mapping = 12;
    }
    else if (ch == '(')
    {
        mapping = 13;
    }
    else if (ch == ')')
    {
        mapping = 14;
    }
    else if (ch == ':')
    {
        mapping = 15;
    }
    else if (ch == '<')
    {
        mapping = 16;
    }
    else if (ch == '>')
    {
        mapping = 17;
    }
    else if (ch == '%')
    {
        mapping = 18;
    }
    else if (ch == '|')
    {
        mapping = 19;
    }
    else if (ch == '&')
    {
        mapping = 20;
    }
    else if (ch == '!')
    {
        mapping = 21;
    }
    else if (ch == '*')
    {
        mapping = 22;
    }
    else if (ch == '"')
    {
        mapping = 23;
    }
    else if (ch == '/')
    {
        mapping = 24;
    }
    else if (ch == ' ')
    {
        mapping = 25;
    }
    else if (ch == '\n')
    {
        mapping = 26;
    }
    else if(ch==',')
    {
        mapping = 27;
    }
    else
    {
        mapping = statusIndex-2; // other
    }

    return mapping;
}

bool accept(int state)
{
    if(T[state][statusIndex]==1)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool error(int state)
{
    if (T[state][statusIndex] == -1)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool meow(int state)
{
    if (T[state][statusIndex] == 2)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool isIdentifier(int state)
{
    if(state==2)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool isNumber(int state)
{
    if(state==6)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool isPunctuation(int state)
{
    if(state==18 || state==19 || state==20 || state==21||state==22||state==23||state==25||state==65)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool isOperator(int state)
{
    if(state==13 || state==15 || state==12||state==14 || state==27 || state==28 || state == 29 || state == 30 || state == 32 || state == 33 || state == 34 || state == 35 || state == 37 || state == 49 || state == 38 || state == 40 || state == 42 || state == 44 || state == 45 || state == 59)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool isPotentialKeyword(int state)
{
    if(state==57 || state==52 || state==55)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool isStringLiteral(int state)
{
    if(state==47)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void updateIdentifierTable(string lexeme, fstream & symbolFile, ofstream& tokenFile)
{
    symbolFile.clear();
    symbolFile.seekg(0, ios::beg);
    int line=0;
    string identifier="a";
    bool found = false;
    
    symbolFile >> identifier >> identifier >> identifier >> identifier;
    while (found == false && symbolFile >> line >> identifier)
    {
        
        if(identifier==lexeme)
        {
            found = true;
            //tokenFile << "<identifier, " + to_string(line) + ">\n";
            tokenFile << "<identifier, " + lexeme + ">\n";
        }
    }
    symbolFile.clear();
    
    if(found==false)
    {
        //tokenFile << "<identifier, " + to_string(symbolTableLine) + ">\n";
        tokenFile << "<identifier, " + lexeme + ">\n";
        symbolFile << to_string(symbolTableLine) + " " + lexeme + "\n";
        symbolTableLine++;
    }

}

bool isKeyword(int & state,string lexeme)
{
    bool returnValue = false;
    if(lexeme=="input->")
    {
        returnValue = true;
    }
    else if(lexeme=="output<-")
    {
        returnValue = true;
    }
    else if(lexeme=="input")
    {
        state = 50;
        returnValue = false;
    }
    else if(lexeme=="output")
    {
        state = 53;
        returnValue = false;
    }
    else if(lexeme=="asm")
    {
        returnValue = true;
    }
    else if (lexeme == "Wagarna")
    {
        returnValue = true;
    }
    else if (lexeme == "new")
    {
        returnValue = true;
    }
    else if (lexeme =="this")
    {
        returnValue = true;
    }
    else if (lexeme == "auto")
    {
        returnValue = true;
    }
    else if (lexeme == "enum")
    {
        returnValue = true;
    }
    else if (lexeme == "operator")
    {
        returnValue = true;
    }
    else if (lexeme == "throw")
    {
        returnValue = true;
    }
    else if (lexeme == "Mantiqi")
    {
        returnValue = true;
    }
    else if (lexeme == "explicit")
    {
        returnValue = true;
    }
    else if (lexeme == "private")
    {
        returnValue = true;
    }
    else if (lexeme =="True")
    {
        returnValue = true;
    }
    else if (lexeme == "break")
    {
    }
    else if (lexeme == "export")
    {
        returnValue = true;
    }
    else if (lexeme == "protected")
    {
        returnValue = true;
    }
    else if (lexeme == "try")
    {
        returnValue = true;
    }
    else if (lexeme == "case")
    {
        returnValue = true;
    }
    else if (lexeme == "extern")
    {
        returnValue = true;
    }
    else if (lexeme == "public")
    {
        returnValue = true;
    }
    else if (lexeme == "typedef")
    {
        returnValue = true;
    }
    else if (lexeme == "catch")
    {
        returnValue = true;
    }
    else if (lexeme == "False")
    {
        returnValue = true;
    }
    else if (lexeme == "register")
    {
        returnValue = true;
    }
    else if (lexeme == "typeid")
    {
        returnValue = true;
    }
    else if (lexeme == "Harf")
    {
        returnValue = true;
    }
    else if (lexeme == "Ashriya")
    {
        returnValue = true;
    }
    else if (lexeme == "typename")
    {
        returnValue = true;
    }
    else if (lexeme == "Adadi")
    {
        returnValue = true;
    }
    else if (lexeme == "class")
    {
        returnValue = true;
    }
    else if (lexeme == "for")
    {
        returnValue = true;
    }
    else if (lexeme == "Wapas")
    {
        returnValue = true;
    }
    else if (lexeme == "union")
    {
        returnValue = true;
    }
    else if (lexeme == "const")
    {
        returnValue = true;
    }
    else if (lexeme == "dost")
    {
        returnValue = true;
    }
    else if (lexeme == "short")
    {
        returnValue = true;
    }
    else if (lexeme == "unsigned")
    {
        returnValue = true;
    }
    else if (lexeme == "goto")
    {
        returnValue = true;
    }
    else if (lexeme == "signed")
    {
        returnValue = true;
    }
    else if (lexeme == "using")
    {
        returnValue = true;
    }
    else if (lexeme == "continue")
    {
        returnValue = true;
    }
    else if (lexeme == "Agar")
    {
        returnValue = true;
    }
    else if (lexeme == "sizeof")
    {
        returnValue = true;
    }
    else if (lexeme == "virtual")
    {
        returnValue = true;
    }
    else if (lexeme == "default")
    {
        returnValue = true;
    }
    else if (lexeme == "inline")
    {
        returnValue = true;
    }
    else if (lexeme == "static")
    {
        returnValue = true;
    }
    else if (lexeme == "Khali")
    {
        returnValue = true;
    }
    else if (lexeme == "delete")
    {
        returnValue = true;
    }
    else if (lexeme == "volatile")
    {
        returnValue = true;
    }
    else if (lexeme == "do")
    {
        returnValue = true;
    }
    else if (lexeme == "long")
    {
        returnValue = true;
    }
    else if (lexeme == "struct")
    {
        returnValue = true;
    }
    else if (lexeme == "double")
    {
        returnValue = true;
    }
    else if (lexeme == "mutable")
    {
        returnValue = true;
    }
    else if (lexeme == "switch")
    {
        returnValue = true;
    }
    else if (lexeme == "while")
    {
        returnValue = true;
    }
    else if (lexeme == "namespace")
    {
        returnValue = true;
    }
    else if (lexeme == "template")
    {
        returnValue = true;
    }
    else if (lexeme == "Marqazi")
    {
        returnValue = true;
    }
    else if (lexeme == "Matn")
    {
        returnValue = true;
    }
    else
    {
        state = 58;
    }
    return returnValue;
}

string fakeRead(char* IB1, char* IB2, int lexemeBegin, int forward, char lexemeBeginWhere, char forwardWhere)
{
    string lexeme = "";
    if (lexemeBeginWhere == '1')
    {
        if (forwardWhere == '1')
        {
            while (lexemeBegin < forward - 1)
            {
                lexeme += IB1[lexemeBegin];
                lexemeBegin++;
            }
        }
        else
        {
            while (lexemeBegin < 25)
            {
                lexeme += IB1[lexemeBegin];
                lexemeBegin++;
            }
            lexemeBegin = 0;
            while (lexemeBegin < forward - 1)
            {
                lexeme += IB2[lexemeBegin];
                lexemeBegin++;
            }
            lexemeBeginWhere = '2';

        }
    }
    else
    {
        if (forwardWhere == '1')
        {
            while (lexemeBegin < 25)
            {
                lexeme += IB2[lexemeBegin];
                lexemeBegin++;
            }
            lexemeBegin = 0;
            while (lexemeBegin < forward - 1)
            {
                lexeme += IB1[lexemeBegin];
                lexemeBegin++;
            }
            lexemeBeginWhere = '1';
        }
        else
        {
            while (lexemeBegin < forward - 1)
            {
                lexeme += IB2[lexemeBegin];
                lexemeBegin++;
            }
        }
    }

    return lexeme;
}

void scanner(char* IB1, char* IB2, int& lexemeBegin, int& forward, char& lexemeBeginWhere, char& forwardWhere, ifstream& file, ofstream& tokenFile, ofstream& errorFile, fstream& symbolFile, ofstream& literalFile)
{
    symbolFile << "Format: <Position> <Identifier Name>\n";
    literalFile << "Format: <Position> <Literal>\n";
    errorFile << "Each line is a lexical error\n";
    int state = 0;
    char ch = 'a';
    
    if((fileEnd==true && forward<=stopPoint) || fileEnd == false)
    {
        ch = getNextch(IB1,IB2,lexemeBegin, forward, lexemeBeginWhere, forwardWhere, file);
    }
    
    while((fileEnd == true && forward <= stopPoint) || fileEnd == false || state==58 || state==50 || state==53)
    {
        while(((fileEnd == true && forward <= stopPoint) || fileEnd == false) && !accept(state) && !error(state) && !meow(state))
        {
            int newState = T[state][mapper(ch)];

            if(Adv[state][mapper(ch)]==1)
            {
                ch= getNextch(IB1, IB2, lexemeBegin, forward, lexemeBeginWhere, forwardWhere, file);
            }
            
            state = newState;
        }
        if(!((fileEnd == true && forward <= stopPoint) || fileEnd == false) && !accept(state) && !error(state) && !meow(state))
        {
            state = T[state][statusIndex - 1];
        }
        if(accept(state))
        {
            string lexeme;
            
            if(isIdentifier(state))
            {
                lexeme = getLexeme(IB1, IB2, lexemeBegin, forward, lexemeBeginWhere, forwardWhere, state);
                cout << "valid lexeme: " << lexeme << endl;
                updateIdentifierTable(lexeme, symbolFile, tokenFile);
                
            }
            else if(isNumber(state))
            {
                lexeme = getLexeme(IB1, IB2, lexemeBegin, forward, lexemeBeginWhere, forwardWhere, state);
                cout << "valid lexeme: " << lexeme << endl;
                tokenFile << "<number, " +lexeme+ ">\n";
            }
            else if(isPunctuation(state))
            {
                lexeme = getLexeme(IB1, IB2, lexemeBegin, forward, lexemeBeginWhere, forwardWhere, state);
                cout << "valid lexeme: " << lexeme << endl;
                tokenFile << "<punctuation, " + lexeme + ">\n";
            }
            else if(isOperator(state))
            {
                lexeme = getLexeme(IB1, IB2, lexemeBegin, forward, lexemeBeginWhere, forwardWhere, state);
                cout << "valid lexeme: " << lexeme << endl;
                tokenFile << "<operator, " + lexeme + ">\n";
            }
            else if(isPotentialKeyword(state))
            {
                lexeme = fakeRead(IB1, IB2, lexemeBegin, forward, lexemeBeginWhere, forwardWhere);
                if(isKeyword(state,lexeme)==true)
                {
                    lexeme = getLexeme(IB1, IB2, lexemeBegin, forward, lexemeBeginWhere, forwardWhere,state);
                    tokenFile << "<keyword, " + lexeme + ">\n";
                    cout << "valid lexeme: " << lexeme << endl;
                }
            }
            else if(isStringLiteral(state))
            {
                lexeme = getLexeme(IB1, IB2, lexemeBegin, forward, lexemeBeginWhere, forwardWhere, state);
                cout << "valid lexeme: " << lexeme << endl;
                tokenFile << "<literal, " + to_string(literalTableLine) + ">\n";
                literalFile << to_string(literalTableLine) + " " + lexeme + "\n";
                literalTableLine++;
            }
        }
        else if(error(state))
        {
            string lexeme = getLexeme(IB1, IB2, lexemeBegin, forward, lexemeBeginWhere, forwardWhere,state);
            cout << "Invalid lexeme: " << lexeme << endl;
            errorFile << lexeme + "\n";

        }
        else if(meow(state))
        {
            string lexeme = getLexeme(IB1, IB2, lexemeBegin, forward, lexemeBeginWhere, forwardWhere,state);
            cout << "Discarded lexeme: " << lexeme << endl;
        }
    }   
}

int main()
{
    loadTransitionTable();
    loadAdvanceTable();

    ifstream file("test_code_22L-6552.txt");
    ofstream tokenFile("Token_22L-6552.txt");
    ofstream errorFile("Error_22L-6552.txt");
    fstream symbolFile("Symbol_Table_22L-6552.txt", ios::in | ios::out| ios::trunc);
    ofstream literalFile("Literal_Table_22L-6552.txt");
    if (!file) {
        cerr << "Error opening code file!" << endl;
        return 1;
    }
    if (!tokenFile.is_open()) {
        std::cerr << "Failed to open token file!" << std::endl;
        return 1; // Exit the program with an error code
    }
    if (!errorFile.is_open()) {
        std::cerr << "Failed to open error file!" << std::endl;
        return 1; // Exit the program with an error code
    }
    if (!symbolFile.is_open()) {
        std::cerr << "Failed to open symbol file!" << std::endl;
        return 1; // Exit the program with an error code
    }
    if (!literalFile.is_open()) {
        std::cerr << "Failed to open literal file!" << std::endl;
        return 1; // Exit the program with an error code
    }

    char IB1[26];
    char IB2[26];
    
    int lexemeBegin=0;
    char lexemeBeginWhere = '1';
    int forward=0;
    char forwardWhere = '1';

    loadBuffer(IB1, file);
    scanner(IB1, IB2, lexemeBegin, forward, lexemeBeginWhere, forwardWhere,file,tokenFile,errorFile,symbolFile,literalFile);

    file.close();
    tokenFile.close();
    errorFile.close();
    symbolFile.close();
    literalFile.close();
}