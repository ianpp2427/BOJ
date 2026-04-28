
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

long long dp[2][91];

int main(void) {
	ios::sync_with_stdio(false); cin.tie(nullptr);

	dp[1][1] = 1;
	dp[0][2] = 1;

	int n;
	cin >> n;

	for (int i = 3; i <= n; i++) {
		dp[0][i] = dp[0][i - 1] + dp[1][i - 1];
		dp[1][i] = dp[0][i - 1];
	}

	cout << dp[0][n] + dp[1][n] << '\n';
	return 0;
}
