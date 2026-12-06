#include <cctype>
#include <fstream>
#include <iostream>
#include <queue>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

int main() {
	ifstream inputFile("text.txt");
	string line;

	unordered_map<int, vector<int>> m;
	while(getline(inputFile, line)) {
		int s = stoi(line.substr(0, line.find('-')));
		string r = line.substr(line.find('-')+1);
		while(r.length()) {
			int k = stoi(r.substr(0, r.find(',') == string::npos ? r.length() : r.find(',')));
			r = r.find(',') == string::npos ? string() : r.substr(r.find(',')+1);
			m[s].emplace_back(k);
			m[k].emplace_back(s);
		}
	}

	unordered_map<int, bool> visited;
	queue<int> q;
	for(auto& [n, v]: m)
		if(v.size() == 2) {
			visited[n] = true;
			q.emplace(n);
		}

	int ans;
	while(!q.empty()) {
		int s = q.size();
		if(s == 1)
			ans = q.front();
		while(s--) {
			for(int& i:m[q.front()]) 
				if(!visited[i]) {
					visited[i] = true;
					q.emplace(i);
				}
			m[q.front()].clear();
			q.pop();
		}
	}
	cout << ans;

	inputFile.close();
	return 0;
}
