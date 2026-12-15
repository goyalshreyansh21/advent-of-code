#include <algorithm>
#include <fstream>
#include <iostream>
#include <queue>
#include <set>
#include <string>
#include <utility>
#include <vector>

using namespace std;

class Node {
public:
	vector<pair<int,int>> pos;
	int g = 0, h = 0;
	int f() const {
		return g + h;
	}

	Node(vector<pair<int,int>>& v, int g, int h) : pos(v), g(g), h(h) {}

	bool operator < (const Node& b) const {
		return this->f() == b.f() ? this->h > b.h : this->f() > b.f();
	}
};

int dir[5] = {0, -1, 0, 1, 0};

int path(vector<string>& m, vector<pair<int,int>>& start, vector<vector<int>>& d) {
	auto mx = [&](vector<pair<int,int>>& pos) -> int {
		int ans = 0;
		for(pair<int, int>& p:pos)
			ans = max(ans, d[p.first][p.second]);
		return ans;
	};

	priority_queue<Node> pq;
	pq.emplace(start, 0, mx(start));
	set<vector<pair<int,int>>> visited;

	while(!pq.empty()) {
		auto cur = pq.top();
		pq.pop();

		if(visited.count(cur.pos))
			continue;
		visited.insert(cur.pos);

		if(cur.h == 0)
			return cur.g;

		for(int i=0; i<4; i++) {
			vector<pair<int,int>> next = cur.pos;
			for(auto& [x, y]: next) {
				int dx = x + dir[i], dy = y + dir[i+1];
				if(m[dx][dy] != '#')
					x = dx, y = dy;
			}
			pq.emplace(next, cur.g+1, mx(next));
		}
	}
	return -1;
}

vector<vector<int>> distances(vector<string> &m, vector<pair<int,int>>& target) {
	vector ans(m.size(), vector<int>(m[0].length(), -1));
	queue<pair<int,int>> q;
	for(pair<int,int>& t:target) {
		ans[t.first][t.second] = 0;
		q.emplace(t);
	}
	while(!q.empty()) {
		auto [x, y] = q.front();
		q.pop();

		for(int i=0; i<4; i++) {
			int dx = x + dir[i], dy = y + dir[i+1];
			if(m[dx][dy] != '#' && ans[dx][dy] == -1) {
				ans[dx][dy] = ans[x][y] + 1;
				q.emplace(dx,dy);
			}		
		}
	}
	return ans;
}

int mn(vector<string> &m) {
	vector<pair<int,int>> start, target;
	for(int i=0; i<m.size(); i++)
		for(int j=0; j<m[0].length(); j++)
			if(m[i][j] == '@')
				start.emplace_back(i, j);
			else if(m[i][j] == 'S')
				target.emplace_back(i, j);

	vector d = distances(m, target);
	return path(m, start, d);
}

int main() {
	ifstream inputFile("text.txt");
	string line;

	vector<string> m;
	int ans = 1;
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
