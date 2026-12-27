#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

vector<string> v;

unordered_map<char, int> cost = {{'|', 2}, {'-', 3}, {'F', 5}, {'7', 7}, {'L', 11}, {'J', 13}, {'.', 0}, {'#', 0}};

bool valid(int i, int j) {
	return i >= 0 && i < v.size() && j >= 0 && j < v[0].length();
}

bool left(int i, int j) {
	return valid(i, j-1) && (v[i][j-1] == '-' || v[i][j-1] == 'L' || v[i][j-1] == 'F');
}

bool leftOptional(int i, int j) {
	return valid(i, j-1) && v[i][j-1] == '.';
}

bool up(int i, int j) {
	return valid(i-1, j) && (v[i-1][j] == '|' || v[i-1][j] == 'F' || v[i-1][j] == '7');
}

bool upOptional(int i, int j) {
	return valid(i-1, j) && v[i-1][j] == '.';
}

bool right(int i, int j) {
	return valid(i, j+1) && (v[i][j+1] == 'J' || v[i][j+1] == '7' || v[i][j+1] == '-');
}

bool rightOptional(int i, int j) {
	return valid(i, j+1) && v[i][j+1] == '.';
}

bool down(int i, int j) {
	return valid(i+1, j) && (v[i+1][j] == 'J' || v[i+1][j] == 'L' || v[i+1][j] == '|');
}

bool downOptional(int i, int j) {
	return valid(i+1, j) && v[i+1][j] == '.';
}

char fill(int i, int j) {
	bool u = up(i, j), l = left(i, j), r = right(i, j), d = down(i, j), cu = upOptional(i, j), cd = downOptional(i, j), cl = leftOptional(i, j), cr = rightOptional(i, j);
	int optional = cu + cd + cr + cl, mandatory = u + l + r + d;

	if(mandatory == 2) {
		if(r && d)
			return 'F';
		if(l && r)
			return '-';
		if(l && d)
			return '7';
		if(u && l)
			return 'J';
		if(u && d)
			return '|';
		if(u && r)
			return 'L';
	}

	if(mandatory == 1 && optional == 1) {
		if(r)
			return cu ? 'L' : (cd ? 'F' : '-');
		if(l)
			return cu ? 'J' : (cd ? '7' : '-');
		if(u)
			return cr ? 'L' : (cl ? 'J' : '|');
		if(d)
			return cr ? 'F' : (cl ? '7' : '|');
	}

	if(mandatory == 0 && optional == 2) {
		if(cr && cd)
			return 'F';
		if(cl && cr)
			return '-';
		if(cl && cd)
			return '7';
		if(cu && cl)
			return 'J';
		if(cu && cd)
			return '|';
		if(cu && cr)
			return 'L';
	}

	return '.';
};

bool fill() {
	bool changed = false;
	do {
		changed = false;
		for(int i=0; i<v.size(); i++)
			for(int j=0; j<v[0].length(); j++)
				if(v[i][j] == '.') {
					int o = upOptional(i, j) + downOptional(i, j) + leftOptional(i, j) + rightOptional(i, j);
					int m = up(i, j) + left(i, j) + right(i, j) + down(i, j);

					if(m > 2 || o + m < 2)
						return false;
					v[i][j] = fill(i, j);
					if(v[i][j] != '.')
						changed = true;
				}
	} while(changed);
	return true;
}

bool conflict(int i, int j, char c) {
	if((c == 'L' || c == 'J' || c == '|') && !up(i, j) && !upOptional(i, j))
		return true;
	if((c == '7' || c == 'F' || c == '|') && !down(i, j) && !downOptional(i, j))
		return true;
	if((c == 'L' || c == 'F' || c == '-') && !right(i, j) && !rightOptional(i, j))
		return true;
	if((c == '7' || c == 'J' || c == '-') && !left(i, j) && !leftOptional(i, j))
		return true;
	if(up(i, j) && !(c == 'L' || c == 'J' || c == '|'))
		return true;
	if(down(i, j) && !(c == '7' || c == 'F' || c == '|'))
		return true;
	if(right(i, j) && !(c == 'L' || c == 'F' || c == '-'))
		return true;
	if(left(i, j) && !(c == '7' || c == 'J' || c == '-'))
		return true;
	return false;
}

bool verify() {
	int unblocked = 0;
	for(int i=0; i<v.size(); i++) {
		for(int j=0; j<v[0].length(); j++) {
			if(v[i][j] == '#')
				continue;
			unblocked++;
			if(v[i][j] != '.' && conflict(i, j, v[i][j]))
				return false;
		}
	}

	vector visited(v.size(), vector<bool>(v[0].length()));
	for(int i=0; i<v.size(); i++) {
		for(int j=0; j<v[0].length(); j++) {
			if(v[i][j] == '#' || v[i][j] == '.' || visited[i][j])
				continue;
			int x = i, y = j, px = -1, py = -1, cur = 0;
			while(true) {
				visited[x][y] = true;
				cur++;
				int dx = -1, dy = -1;
				if(up(x, y) && (v[x][y] == '|' || v[x][y] == 'J' || v[x][y] == 'L') && !(x-1 == px && y == py))
					dx = x-1, dy = y;
				else if(down(x, y) && (v[x][y] == '|' || v[x][y] == '7' || v[x][y] == 'F') && !(x+1 == px && y == py))
					dx = x+1, dy = y;
				else if(right(x, y) && (v[x][y] == '-' || v[x][y] == 'L' || v[x][y] == 'F') && !(x == px && y+1 == py))
					dx = x, dy = y+1;
				else if(left(x, y) && (v[x][y] == '-' || v[x][y] == 'J' || v[x][y] == '7') && !(x == px && y-1 == py))
					dx = x, dy = y-1;
				else
					break;
	
				if(dx == i && dy == j)
					return cur == unblocked;
	
				px = x, py = y;
				x = dx, y = dy;
			}
		}
	}
	return true;
}

bool backtrack() {
	if(!fill() || !verify())
		return false;

	int x = -1, y = -1;
	vector<char> candidates;
	for(int i=0; i<v.size() && candidates.size()!=2; i++)
		for(int j=0; j<v[0].length() && candidates.size()!=2; j++)
			if(v[i][j] == '.') {
				vector<char> temp;
				for(char c:{'|', '-', 'F', 'L', 'J', '7'})
					if(!conflict(i, j, c))
						temp.emplace_back(c);
				if(temp.empty())
					return false;
				if(x == -1 || temp.size() < candidates.size()) {
					x = i, y = j;
					candidates.swap(temp);
				}
			}

	if(x == -1)
		return true;
	
	vector<string> temp = v;
	for(char& c:candidates) {
		v[x][y] = c;
		if(backtrack())
			return true;
		v = temp;
	}
	return false;
}

int main() {
	ifstream inputFile("text.txt");
	string line;
	while(getline(inputFile, line))
		v.emplace_back(line);

	backtrack();

	long long ans = 0;
	for(int i=0; i<v.size(); i++)
		for(int j=0; j<v[0].length(); j++)
			ans += 1LL * cost[v[i][j]] * (1 + i + j*1000);	
	cout << ans;

	inputFile.close();
	return 0;
}
