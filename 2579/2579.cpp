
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

int arr[301][3];
int scores[301];

int main(void) {
	ios::sync_with_stdio(false); cin.tie(nullptr);

	int n;
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> scores[i];
	}
	if (n == 1) {
		cout << scores[1];
		return 0;
	}

	arr[1][1] = scores[1];
	arr[1][2] = 0;
	arr[2][1] = scores[2];
	arr[2][2] = scores[2] + scores[1];

	for (int i = 3; i <= n; i++) {
		arr[i][1] = max(arr[i - 2][1], arr[i - 2][2]) + scores[i];
		arr[i][2] = arr[i - 1][1] + scores[i];
	}

	cout << max(arr[n][1], arr[n][2]) << '\n';
	return 0;
}
