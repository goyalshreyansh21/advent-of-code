#include <fstream>
#include <iostream>
#include <iterator>
#include <string>

using namespace std;

int main() {
	ifstream inputFile("text.txt");
	string line;

	getline(inputFile, line);
	string seed = line.substr(line.find(':')+2);
	getline(inputFile, line);
	int start = stoi(line.substr(line.find(':')+2));
	getline(inputFile, line);
	int length = stoi(line.substr(line.find(':')+2));

	for(int i=1; seed.length() < start + length; i++) {
		string temp = seed.substr(i-1,i);
		seed.append(rbegin(temp), rend(temp));
	}

	cout << seed.substr(start-1, length);

	inputFile.close();
	return 0;
}
