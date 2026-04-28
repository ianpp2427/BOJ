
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

vector<int> arr(100000);

int main(void) {
	ios::sync_with_stdio(false); cin.tie(nullptr);

	int t;
	cin >> t;
	for (int i = 0; i < t; i++) {
		cin >> arr[i];
	}

	int x;
	cin >> x;

	int ans = 0;
	for (int i = 0; i < t - 1; i++) {
		if (arr[i] >= x) continue;
		for (int j = i + 1; j < t; j++) {	
			if (arr[i] + arr[j] == x) ans++;
		}
	}
	cout << ans << '\n';
	return 0;
}
