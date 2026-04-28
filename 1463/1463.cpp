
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

int arr[1000005];

int main(void) {
	ios::sync_with_stdio(false); cin.tie(nullptr);

	int x;
	cin >> x;

	arr[1] = 0;
	for (int i = 2; i <= x; i++) {
		arr[i] = arr[i - 1] + 1;
		if (i % 2 == 0) arr[i] = min(arr[i], arr[i / 2] + 1);
		if (i % 3 == 0) arr[i] = min(arr[i], arr[i / 3] + 1);
	}
	cout << arr[x] << '\n';
	return 0;

}
