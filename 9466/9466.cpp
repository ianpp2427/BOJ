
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

int arr[100001];
bool visited[100001];
bool finished[100001];
int cnt;

void dfs(int cur) {
	visited[cur] = true;

	int next = arr[cur];
	if (!visited[next]) dfs(next);
	else if (!finished[next]) {
		for (int i = next; i != cur; i = arr[i]) {
			cnt++;
		}
		cnt++;
	}

	finished[cur] = true;
}

int main(void) {
	ios::sync_with_stdio(false); cin.tie(nullptr);

	int t;
	cin >> t;

	while (t--) {
		int n;
		cin >> n;

		for (int i = 1; i <= n; i++) {
			cin >> arr[i];
		}

		cnt = 0;
		for (int i = 1; i <= n; i++) {
			visited[i] = false;
			finished[i] = false;
		}

		for (int i = 1; i <= n; i++) {
			if (!visited[i]) dfs(i);
		}

		cout << n - cnt << '\n';

	}
	return 0;
}


