#include <fstream>
#include<iostream>
#include<string>

using namespace std;

int main()
{
	ifstream tokenFile("file.txt");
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
	cout << word1.length() << endl;
	cout << word2.length() << endl;
}