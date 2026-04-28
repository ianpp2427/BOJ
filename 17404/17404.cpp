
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
#include <climits>
using namespace std;

int dp[3][1000][3];
int first[3];


int main(void) {
	ios::sync_with_stdio(false); cin.tie(nullptr);

	int n;
	cin >> n;

	for (int c = 0; c < 3; c++) {
		cin >> first[c];
		for (int z = 0; z < 3; z++) {
			if (z != c) dp[z][0][c] = first[c];
			else dp[z][0][c] = INT_MAX;
		}
	}

	for (int r = 1; r < n; r++) {
		for (int c = 0; c < 3; c++) {
			cin >> dp[0][r][c];
			dp[1][r][c] = dp[0][r][c];
			dp[2][r][c] = dp[1][r][c];


			for (int z = 0; z < 3; z++) {
				if (c == 0) dp[z][r][c] += min(dp[z][r - 1][1], dp[z][r - 1][2]);
				else if (c == 1) dp[z][r][c] += min(dp[z][r - 1][0], dp[z][r - 1][2]);
				else if (c == 2) dp[z][r][c] += min(dp[z][r - 1][0], dp[z][r - 1][1]);
				
			}
		}
	}

	cout << min({ dp[0][n - 1][0], dp[1][n - 1][1], dp[2][n - 1][2] }) << '\n';
	return 0;
}
