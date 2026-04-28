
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
#include <iterator>
using namespace std;

int dp[1000][3];

int main(void) {
	ios::sync_with_stdio(false); cin.tie(nullptr);

	int n;
	cin >> n;
	for (int r = 0; r < n; r++) {
		for (int c = 0; c < 3; c++) {
			cin >> dp[r][c];
			if (r == 0) continue;
			
			if (c == 0) dp[r][c] += min(dp[r - 1][1], dp[r - 1][2]);
			if (c == 1) dp[r][c] += min(dp[r - 1][0], dp[r - 1][2]);
			if (c == 2) dp[r][c] += min(dp[r - 1][0], dp[r - 1][1]);
		}
	}
	cout << *min_element(begin(dp[n - 1]), end(dp[n - 1])) << '\n';
	return 0;
}