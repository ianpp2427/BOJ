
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

vector<int> dp(100001);

int main(void) {
	ios::sync_with_stdio(false); cin.tie(nullptr);

	int n, m;
	cin >> n >> m;
	
	dp[0] = 0;
	for (int i = 1; i <= n; i++) {
		int tmp;
		cin >> tmp;
		dp[i] = tmp + dp[i - 1];
	}

	while (m--) {
		int a, b;
		cin >> a >> b;
		cout << dp[b] - dp[a - 1] << '\n';
	}
	return 0;
}
