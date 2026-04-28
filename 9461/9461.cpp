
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

long long arr[101];

int main(void) {
	ios::sync_with_stdio(false); cin.tie(nullptr);

	arr[1] = 1;
	arr[2] = 1;
	arr[3] = 1;
	arr[4] = 2;
	arr[5] = 2;
	for (int i = 6; i <= 100; i++) {
		arr[i] = arr[i - 5] + arr[i - 1];
	}
	int t;
	cin >> t;
	while (t--) {
		int n;
		cin >> n;
		cout << arr[n] << '\n';
	}
	return 0;
}
