#include <cctype>
#include <fstream>
#include <functional>
#include <sstream>
#include <unordered_set>
#include <vector>
#include <iostream>
#include <string>

using namespace std;

function<int(int)> f(string s) {
	if(s.length() == 1 && isdigit(s[0]))
		return [s](int a) { return a*10 + (s[0]-'0'); };
	if(s[0] == '*')
		return [s](int a) { return a * (s[1]-'0'); };
	if(s[0] == '/')
		return [s](int a) { return a / (s[1]-'0'); };
	if(s == "oct")
		return [](int n) {
			int ans = 0, p = 1;
			while(n) {
				ans += n%8 * p;
				n /= 8;
				p *= 10;
			}
			return ans;
		};
	if(s == "bksp")
		return [](int a) { return a / 10; };
	if(isdigit(s[0]))
		return [s](int a) {
			if(a == 0 && s[0] == '0')
				return s[3]-'0';
            int ans = 0, p = 1;
            while (a) {
				int d = a % 10 == (s[0]-'0') ? (s[3]-'0') : a % 10;
				ans += d * p;
				a /= 10;
				p *= 10;
            }
            return ans;
		};
	return [](int a) { return a; };
}

int main() {
	ifstream inputFile("text.txt");
	string line;
	getline(inputFile, line);

	istringstream iss(line);
	string s;

	vector<function<int(int)>> v;
	while(iss >> s)
		v.emplace_back(f(s.substr(1, s.length()-2)));

	unordered_set<int> set;
	set.insert(0);
	for(int i=0; i<3; i++) {
		unordered_set<int> temp;
		for(auto fun:v)
			for(int n:set)
				temp.insert(fun(n));
		set.swap(temp);
	}

	int ans = 0;
	for(int n:set)
		ans += n;
	cout << ans;

	inputFile.close();
	return 0;
}
