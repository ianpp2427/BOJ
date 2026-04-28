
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

#define series(n) ((long long)(n) * (n + 1) / 2)

int visited[2][500003];

typedef struct Node {
	int value;
	int cnt;
}Node;

int bfs(int n, int k) {
	if (n == k) return 0;
	queue<Node> q;

	q.push({ n, 0 });
	fill(visited[0], visited[0] + 500003, -1);
	fill(visited[1], visited[1] + 500003, -1);

	visited[0][n] = 0;

	while (!q.empty()) {
		Node v = q.front();
		q.pop();

		if (k + series(v.cnt + 1) > 500000) break;

		int eo = (v.cnt + 1) % 2;
		if (v.value * 2 <= 500000 && visited[eo][v.value * 2] == -1) {
			q.push({ v.value * 2, v.cnt + 1 });
			visited[eo][v.value * 2] = v.cnt + 1;
		}
		if (v.value - 1 >= 0 && visited[eo][v.value - 1] == -1) {
			q.push({ v.value - 1, v.cnt + 1 });
			visited[eo][v.value - 1] = v.cnt + 1;
		}
		if (v.value + 1 <= 500000 && visited[eo][v.value + 1] == -1) {
			q.push({ v.value + 1, v.cnt + 1 });
			visited[eo][v.value + 1] = v.cnt + 1;
		}
		if (visited[eo][k + series(v.cnt + 1)] != -1) return v.cnt + 1;
	}
	return -1;
}

int main(void) {
	ios::sync_with_stdio(false); cin.tie(nullptr);

	int n, k;
	cin >> n >> k;

	int ans = bfs(n, k);
	cout << ans << '\n';
	return 0;
}
