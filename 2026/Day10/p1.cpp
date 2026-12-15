#include <array>
#include <fstream>
#include <iostream>
#include <queue>
#include <string>
#include <vector>

using namespace std;

int dir[5] = {0, -1, 0, 1, 0};

int path(vector<string>& m, int i, int j) {
	priority_queue<array<int, 3>> pq;
	vector visited(m.size(), vector<bool>(m[0].length()));
	pq.push({0, i, j});
	visited[i][j] = true;

	while(!pq.empty()) {
		auto [d, x, y] = pq.top();
		pq.pop();
		if(m[x][y] == 'S')
			return -d;
		
		for(int n=0; n<4; n++) {
			int dx = x + dir[n], dy = y + dir[n+1];
			if(m[dx][dy] != '#' && !visited[dx][dy]) {
				visited[dx][dy] = true;
				pq.push({d-1, dx, dy});
			}
		}
	}
	return -1;
}

int mn(vector<string>& m) {
	int ans = 0;
	for(int i=0; i<m.size(); i++)
		for(int j=0; j<m[0].length(); j++)
			if(m[i][j] == '@')
				ans += path(m, i, j);
	return ans;
}

int main() {
	ifstream inputFile("text.txt");
	string line;

	vector<string> m;
	long long ans = 1;
	while(getline(inputFile, line))
		if(line.empty()) {
			ans *= mn(m);
			m.clear();
		} else
			m.emplace_back(line);
	
	ans *= mn(m);
	cout << ans;

	inputFile.close();
	return 0;
}
