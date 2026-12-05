#include <fstream>
#include <iostream>
#include <string>

using namespace std;

bool possible(string& s, int l) {
	char c;
	for(int k=0; k<l; k++) {
		c = '#';	
		for(int i=k; i<s.length(); i+=l) {
			if(s[i] == '?')
				continue;
			if(c == '#')
				c = s[i];
			if(s[i] != c)
				return false;
		}
	}
	return true;
}

int main() {
	ifstream inputFile("text.txt");
	string line, s;
	while(getline(inputFile, line))
		s += line;

	int ans = 0;	
	for(int i=1; i<=s.length(); i++)
		if(possible(s, i)) {
			ans = i;
			break;
		}

	cout << ans;

	inputFile.close();
	return 0;
}
