#include <cctype>
#include <cmath>
#include <fstream>
#include <iostream>
#include <queue>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

using namespace std;

int target = 2026;
unordered_map<int, int> distances(unordered_map<int, vector<int>>& m, int i) {
	unordered_map<int, int> ans = {{i, 0}};
	queue<int> q;
	q.emplace(i);

	while(!q.empty()) {
		for(int& i:m[q.front()])
			if(!ans.contains(i)) {
				ans[i] = ans[q.front()] + 1;
				q.emplace(i);
			}
		q.pop();
	}
	return ans;
}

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

	unordered_map<int,int> v[3];
	pair<int,int> pos[3] = {{47,30}, {29,59}, {56,35}};
	for(int i=0; i<3; i++)
		v[i] = distances(m, i+1);

	int corners[4] = {}, i = 0;
	for(auto &[n, v] : m)
		if (v.size() == 2) 
			corners[i++] = n;

	int l = sqrt(m.size());
	vector<pair<int,int>> candidates[4];
	for(int i=0; i<4; i++)
		for(int x=pos[0].first-l; x<=pos[0].first+l; x++)
			for(int y=pos[0].second-l; y<=pos[0].second+l; y++) {
				int d1 = abs(x-pos[0].first) + abs(y-pos[0].second);
				int d2 = abs(x-pos[1].first) + abs(y-pos[1].second);
				int d3 = abs(x-pos[2].first) + abs(y-pos[2].second);
				if(d1 == v[0][corners[i]] && d2 == v[1][corners[i]] && d3 == v[2][corners[i]])
					candidates[i].emplace_back(x,y);
			}

	int mnx = 0, mny = 0;
	pair<int, int> c0;
	for(auto p0: candidates[0])
		for(auto p1: candidates[1])
            for(auto p2: candidates[2])
				for(auto p3: candidates[3])
					if(p0 != p1 && p0 != p2 && p0 != p3 && p1 != p2 && p1 != p3 && p2 != p3) {
						int x0 = min({p0.first, p1.first, p2.first, p3.first});
						int x1 = max({p0.first, p1.first, p2.first, p3.first});
						int y0 = min({p0.second, p1.second, p2.second, p3.second});
						int y1 = max({p0.second, p1.second, p2.second, p3.second});
						if(x1-x0 == l-1 && y1-y0 == l-1 && x0 <= 29 && x1 >= 56 && y0 <= 30 && y1 >= 59)
							mnx = x0, mny = y0, c0 = p0;
					}

	auto vc = distances(m, corners[0]);

	pair<int, int> ans;
	for(int x=mnx; x<mnx+l; x++)
		for(int y=mny; y<mny+l; y++) {
			int d1 = abs(x - pos[0].first) + abs(y - pos[0].second);
			int d2 = abs(x - pos[1].first) + abs(y - pos[1].second);
			int d3 = abs(x - pos[2].first) + abs(y - pos[2].second);
			int dc = abs(x - c0.first) + abs(y - c0.second);
			if(d1 == v[0][target] && d2 == v[1][target] && d3 == v[2][target] && dc == vc[target])
				ans = {x, y};
		}
	cout << ans.first << ',' << ans.second;

	inputFile.close();
	return 0;
}
