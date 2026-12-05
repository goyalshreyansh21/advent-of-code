#include <fstream>
#include <iostream>

using namespace std;

string s = "roygbv", t = "rvbgyo";

int main() {
	ifstream inputFile("text.txt");
	string line;
	getline(inputFile, line);

	int freq[26] = {};
	for(char& c:line) {
		freq[c-'a']++;
	}

	int i = 0;
	for(char& c:t)
		while(freq[c-'a']-- != 0)
			line[i++] = c;
	
	int ans = 0, p = 0;
	for(char& c:line) {
		auto it = s.find(c, p+1);
		if(it == string::npos) {
			ans += 6-p;
			it = s.find(c);
			p = 0;
		}
		ans += it - p;
		p = it;
	}
	cout << ans;

	inputFile.close();
	return 0;
}
