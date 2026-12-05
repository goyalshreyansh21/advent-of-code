#include <algorithm>
#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

int main() {
	ifstream inputFile("text.txt");
	string line;
	unordered_map<int, int> freq;

	while (getline(inputFile, line)) {
		int n = stoi(line);
		freq[n]++;
	}

	vector<pair<int, int>> v;
	for (auto &[n, f] : freq)
		v.emplace_back(-f, n);

	sort(begin(v), end(v));
	cout << v[0].second * v[1].second * v[2].second << endl;

	inputFile.close();
	return 0;
}
