#include <cmath>
#include <fstream>
#include <iostream>
#include <string>

using namespace std;

char getChar(long long k, string& s) {
	long long l = k - s.length();
	while(l >= 0) {
		// l + (i-1) * i / 2 <= k -> min i with k length
		long long i = floor((sqrt(1.0 + (l << 3)) - 1.0) / 2.0) + 1;
		// len after i-1 iterations -> next iteration adds kth char
		long long c = s.length() + ((i * (i-1)) >> 1);

		// if target char is xth char to be added, then it was xth char from back of 2i-2
		k = ((i-1) << 1) - (k - c);
		l = k - s.length();
	}
	return s[k];
}

int main() {
	ifstream inputFile("text.txt");
	string line;

	getline(inputFile, line);
	string seed = line.substr(line.find(':')+2);
	getline(inputFile, line);
	long long start = stoi(line.substr(line.find(':')+2)) + 100000000000000;
	getline(inputFile, line);
	int length = stoi(line.substr(line.find(':')+2));
	
	for(int i=0; i<length; i++)
		cout << getChar(start-1+i, seed);

	inputFile.close();
	return 0;
}
