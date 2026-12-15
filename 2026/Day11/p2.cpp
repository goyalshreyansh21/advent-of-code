#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <iterator>
#include <regex>
#include <string>
#include <tuple>
#include <vector>

using namespace std;

regex p1(R"(acc = acc \+ ([\+-]?\d+)(?: if acc ([><]) ([\+-]?\d+))?)");
regex p2(R"(acc = ([\+-]?\d+) - acc(?: if acc ([><]) ([\+-]?\d+))?)");

tuple<long long, long long, bool, char, long long> nxt(long long l, long long r, string& line) {
	smatch s;
	if(regex_match(line, s, p1))
		return s[2].matched ? 
			make_tuple(l - stoll(s[1]), r - stoll(s[1]), true, s[2].str()[0], stoll(s[3])) : make_tuple(l - stoll(s[1]), r - stoll(s[1]), false, ' ', 0LL);
	regex_match(line, s, p2);
	return s[2].matched ? 
		make_tuple(stoll(s[1]) - r, stoll(s[1]) - l, true, s[2].str()[0], stoll(s[3])) : make_tuple(stoll(s[1]) - r, stoll(s[1]) - l, false, ' ', 0LL);
}

void rev_op(vector<pair<long long, long long>>& ans, string& line) {
	vector<pair<long long, long long>> temp;
	for(auto& [l,r]:ans) {
		auto [nl, nr, conditional, op, limit] = nxt(l, r, line);
		if(!conditional)
			temp.emplace_back(nl, nr);
		else {
			if(op == '<') {
				if(nr < limit)
					temp.emplace_back(nl, nr);
				else if(nr >= limit && nl < limit)
					temp.emplace_back(nl, limit-1);
				if(l >= limit)
					temp.emplace_back(l, r);
				else if(l < limit && r >= limit)
					temp.emplace_back(limit, r);
			} else {
				if(nl > limit)
					temp.emplace_back(nl, nr);
				else if(nr > limit && nl <= limit)
					temp.emplace_back(limit+1, nr);
				if(r <= limit)
					temp.emplace_back(l, r);
				else if(l <= limit && r > limit)
					temp.emplace_back(l, limit);

			}
		}
	}
	sort(begin(temp), end(temp));
	vector<pair<long long, long long>> combined;
	for(int i=0; i<temp.size(); ) {
		int j = i+1;
		auto [l, r] = temp[i];
		while(j<temp.size() && temp[j].first <= r+1)
			r = max(r, temp[j++].second);
		combined.emplace_back(l, r);
		i = j;
	}
	ans.swap(combined);
}

int main() {
	ifstream inputFile("text.txt");
	string line;

	vector<string> v;
	while(getline(inputFile, line))
		v.emplace_back(line);
	reverse(begin(v), end(v));

	vector<pair<long long, long long>> q;
	q.emplace_back(2026, 2026);

	smatch s;
	for(string& l:v) 
		rev_op(q, l);

	long long ans = 0;
	for(auto& [l, r]: q)
		ans += r-l+1;
	cout << ans;

	inputFile.close();
	return 0;
}
