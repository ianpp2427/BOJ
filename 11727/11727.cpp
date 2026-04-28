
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

int dp[1001];

int main(void) {
	ios::sync_with_stdio(false); cin.tie(nullptr);

	dp[1] = 1;
	dp[2] = 3;
	int n;
	cin >> n;
	for (int i = 3; i <= n; i++) {
		dp[i] = (dp[i - 1] + dp[i - 2] * 2) % 10007;
	}
	cout << dp[n] << '\n';
	return 0;
}
