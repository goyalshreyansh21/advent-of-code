#include <fstream>
#include <iostream>
#include <regex>
#include <string>
#include <unordered_map>
#include <utility>
#include <z3++.h>

using namespace std;

regex p1(R"((\w+) is at (\d+),(\d+))");
regex p2(R"((\w+) is ([+-]\d+),([+-]\d+) from (\w+))");
regex p3(R"((\w+) is between (\w+) and (\w+))");

z3::context ctx;
z3::solver solver(ctx);

unordered_map<string, pair<z3::expr, z3::expr>> m;

pair<z3::expr, z3::expr> vars(string s) {
	if(m.contains(s))
		return m.at(s);
	z3::expr x = ctx.real_const((s + "_x").c_str()), y = ctx.real_const((s + "_y").c_str());
	m.emplace(s, make_pair(x, y));
	return make_pair(x, y);
}

int main() {
	ifstream inputFile("text.txt");
	string line;

	smatch s;
	while(getline(inputFile, line))
		if(regex_match(line, s, p1)) {
			auto [x, y] = vars(s[1]);
			solver.add(x == stoi(s[2]));
			solver.add(y == stoi(s[3]));
		} else if(regex_match(line, s, p2)) {
			auto [x1, y1] = vars(s[1]);
			auto [x2, y2] = vars(s[4]);
			solver.add(x1 == x2 + stoi(s[2]));
			solver.add(y1 == y2 + stoi(s[3]));
		} else if(regex_match(line, s, p3)) {
			auto [x1, y1] = vars(s[1]);
			auto [x2, y2] = vars(s[2]);
			auto [x3, y3] = vars(s[3]);
			solver.add(2 * x1 == x2 + x3);
			solver.add(2 * y1 == y2 + y3);
		}

	solver.check();
	z3::model ans = solver.get_model();
	auto [x, y] = vars("X");
	cout << ans.eval(x).as_int64() << ',' << ans.eval(y).as_int64();

	inputFile.close();
	return 0;
}
