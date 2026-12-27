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

int main() {
	ifstream inputFile("text.txt");
	string line;
	while(getline(inputFile, line))
		v.emplace_back(line);

	bool changed = false;
	do {
		changed = false;
		for(int i=0; i<v.size(); i++)
			for(int j=0; j<v[0].length(); j++)
				if(v[i][j] == '.') {
					v[i][j] = fill(i, j);
					if(v[i][j] != '.')
						changed = true;
				}
	} while(changed);

	long long ans = 0;
	for(int i=0; i<v.size(); i++)
		for(int j=0; j<v[0].length(); j++)
			ans += 1LL * cost[v[i][j]] * (1 + i + j*1000);	
	cout << ans;

	inputFile.close();
	return 0;
}
