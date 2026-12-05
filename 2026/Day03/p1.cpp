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
				for(int k=1; i+k<v.size() && j+k<v[0].length(); k++)
					if(v[i+k][j+k] == '#' && v[i+k][j] == '#' && v[i][j+k] == '#')
						ans++;
	cout << ans;

	inputFile.close();
	return 0;
}
