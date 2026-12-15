#include <fstream>
#include <iostream>
#include <regex>
#include <string>

using namespace std;

regex p1(R"(acc = acc \+ ([\+-]?\d+)(?: if acc ([><]) ([\+-]?\d+))?)");
regex p2(R"(acc = ([\+-]?\d+) - acc(?: if acc ([><]) ([\+-]?\d+))?)");

long long add(long long cur, long long x, char sign = '#', long long val = 0) {
	if((sign == '>' && cur <= val) || (sign == '<' && cur >= val))
		return cur;
	return cur + x;
}

long long sub(long long cur, long long x, char sign = '#', long long val = 0) {
	if((sign == '>' && cur <= val) || (sign == '<' && cur >= val))
		return cur;
	return x - cur;
}

int main() {
	ifstream inputFile("text.txt");
	string line;

	long long ans = 2026;
	smatch s;
	while(getline(inputFile, line))
		if(regex_match(line, s, p1))
			ans = s[2].matched ? add(ans, stoll(s[1]), s[2].str()[0], stoll(s[3])) : add(ans, stoll(s[1]));
		else if(regex_match(line, s, p2))
			ans = s[2].matched ? sub(ans, stoll(s[1]), s[2].str()[0], stoll(s[3])) : sub(ans, stoll(s[1]));

	cout << ans;

	inputFile.close();
	return 0;
}
