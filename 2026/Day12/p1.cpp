#include <fstream>
#include <iostream>
#include <queue>
#include <string>
#include <tuple>
#include <unordered_map>
#include <utility>
#include <vector>

using namespace std;

enum Direction { N = 3, S = 1, E = 0, W = 2 };

int dir[] = {0, 1, 0, -1, 0};

pair<int,int> cords(Direction d, vector<string>& v) {
	switch (d) {
		case N:
			return make_pair(0, v[0].length() >> 1);
		case S:
			return make_pair(v.size()-1, v[0].length() >> 1);
		case E:
			return make_pair(v.size() >> 1, v[0].length()-1);
		case W:
			return make_pair(v.size() >> 1, 0);
	}
}

unordered_map<char, vector<vector<long long>>> dp[10];
unordered_map<char, vector<string>> m, grid;

void exits(char c) {
	vector<string> v = grid[c];
	vector dis(4, vector<long long>(4, -1));
	for(Direction in:{E, S, W, N}) {
		vector bfs(v.size(), vector<long long>(v[0].length(), -1));
		queue<pair<int, int>> q;
		auto [i, j] = cords(in, v);
		bfs[i][j] = 1;
		q.emplace(i, j);
		while(!q.empty()) {
			auto [x, y] = q.front();
			q.pop();

			for(int k=0; k<4; k++) {
				int dx = x + dir[k], dy = y + dir[k+1];
				if(dx < v.size() && dx >= 0 && dy < v[0].length() && dy >= 0 && v[dx][dy] == '.' && (bfs[dx][dy] == -1 || bfs[dx][dy] > bfs[x][y] + 1)) {
					bfs[dx][dy] = bfs[x][y] + 1;
					q.emplace(dx, dy);
				}
			}
		}

		for(Direction out:{E, S, W, N}) {
			auto [x, y] = cords(out, v);
			dis[in][out] = bfs[x][y];
		}
	}
	dp[0][c] = dis;
	return;
};

vector<vector<long long>> solve(int depth, char curr) {
	if(dp[depth].contains(curr))
		return dp[depth][curr];

	vector<string> start = m[curr];
	int r = start.size(), c = start[0].length();
	vector dis(4, vector<long long>(4, -1));

	for(Direction from:{E, S, W, N}) {
		auto [i, j] = cords(from, start);
		vector ans(r, vector(c, vector<long long>(4,-1)));
		ans[i][j][from] = 0;
		
		priority_queue<tuple<long long, int, int, int>> pq;
		pq.emplace(0, i, j, from);

		while(!pq.empty()) {
			auto [cur, x, y, in] = pq.top();
			pq.pop();
	
			cur *= -1;
			if(cur > ans[x][y][in])
				continue;

			vector<vector<long long>> costs = solve(depth-1, start[x][y]);
			for(Direction out:{E, S, W, N}) {
				long long cost = costs[in][out];
				if(cost != -1 && (ans[x][y][out] == -1 || ans[x][y][out] > cost+cur)) {
					ans[x][y][out] = cost+cur;
					pq.emplace(-ans[x][y][out], x, y, out);
				}
			}

			int dx = x + dir[in], dy = y + dir[in+1], opposite = (in+2) % 4;
			if(dx >= 0 && dx < start.size() && dy >= 0 && dy < start[0].length() && (ans[dx][dy][opposite] == -1 || ans[dx][dy][opposite] > cur)) {
				ans[dx][dy][opposite] = cur;
				pq.emplace(-ans[dx][dy][opposite], dx, dy, opposite);
			}
		}

		for(Direction out:{E, S, W, N}) {
			auto [x, y] = cords(out, start);
			dis[from][out] = ans[x][y][out];
		}
	}

	return dp[depth][curr] = dis;
};

int main() {
	ifstream inputFile("text.txt");
	string line;

	while(getline(inputFile, line)) {
		char c = line.substr(line.find('"')+1)[0];

		for(int i=0; i<2; i++) {
			if(i == 0)
				getline(inputFile, line);
			vector<string> v;
			do {
				getline(inputFile, line);
				v.emplace_back(line);
			} while (!line.empty());
			v.pop_back();
			(i ? grid : m)[c] = v;
		}
		getline(inputFile, line);
		exits(c);
	}

	long long ans = solve(9, 'T')[W][E] - 1;
	cout << ans;

	inputFile.close();
	return 0;
}
