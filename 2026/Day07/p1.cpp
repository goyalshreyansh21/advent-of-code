#include <cctype>
#include <fstream>
#include <iostream>
#include <regex>
#include <string>
#include <unordered_map>

using namespace std;

regex p1(R"((\w+) is at (\d+),(\d+))");
regex p2(R"((\w+) is ([+-]\d+),([+-]\d+) from (\w+))");
regex p3(R"((\w+) is between (\w+) and (\w+))");

int main() {
	ifstream inputFile("text.txt");
	string line;

	unordered_map<string, pair<int, int>> cords;
	unordered_map<string, pair<string,string>> between;
	unordered_map<string, pair<string, pair<int, int>>> dir;

	smatch s;
	while(getline(inputFile, line))
		if(regex_match(line, s, p1))
			cords[s[1]] = {stoi(s[2]), stoi(s[3])};
		else if(regex_match(line, s, p2))
			dir[s[1]] = {s[4], {stoi(s[2]), stoi(s[3])}};
		else if(regex_match(line, s, p3))
			between[s[1]] = {s[2], s[3]};

	auto find = [&](this auto&& self, string target) -> pair<int,int> {
		if(cords.contains(target))
			return cords[target];
		if(between.contains(target)) {
			pair<int,int> p1 = self(between[target].first), p2 = self(between[target].second);
			return cords[target] = {(p1.first + p2.first) >> 1, (p1.second + p2.second) >> 1};
		}
		if(dir.contains(target)) {
			pair<int,int> p = self(dir[target].first);
			return cords[target] = {p.first + dir[target].second.first, p.second + dir[target].second.second};
		}
		return {-1,-1};
	};

	pair<int,int> ans = find("SHOVEL");
	cout << ans.first << ',' << ans.second;

	inputFile.close();
	return 0;
}
