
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

int main(void) {
	ios::sync_with_stdio(false); cin.tie(nullptr);

	int n;
	cin >> n;

	int arr[1000];
	for (int i = 0; i < n; i++) {
		cin >> arr[i];
	}

	sort(arr, arr + n);
	int ans = 0;
	int total = 0;
	for (int i = 0; i < n; i++) {
		total += arr[i];
		ans += total;
	}
	cout << ans << '\n';
	return 0;
}
