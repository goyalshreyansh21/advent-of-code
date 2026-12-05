#include <fstream>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
	ifstream inputFile("text.txt");
	string line;
	vector<string> v;
	while (getline(inputFile, line))
		v.emplace_back(line);

	int ans = 0;
	for(int i=0; i<v.size(); i++)
		for(int j=0; j<v[0].length(); j++)
            if(v[i][j] == '#')
				for(int k=0; k<v.size(); k++)
					for(int l=0; l<v[0].length(); l++)
						if((i!=k || j!=l) && v[k][l] == '#') {
							int dy = l-j, dx = k-i;
							if(i-dy>=0 && j+dx<v[0].length() && v[i-dy][j+dx] == '#' && k-dy>=0 && l+dx<v[0].length() && v[k-dy][l+dx] == '#')
								ans++;
						}
	cout << (ans >> 2);

	inputFile.close();
	return 0;
}
