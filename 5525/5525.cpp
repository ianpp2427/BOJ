
#include <iostream>
#include <string>
#include <vector>
#include <stack>
#include <queue>
#include <tuple>
#include <set>
#include <algorithm>
#include <cmath>
#include <map>
using namespace std;

int mp[500][500];

int main(void) {
	ios::sync_with_stdio(false); cin.tie(nullptr);

	int n, m;
	cin >> n >> m;

	for (int r = 0; r < n; r++) {
		for (int c = 0; c < m; c++) {
			cin >> mp[r][c];
		}
	}
}
