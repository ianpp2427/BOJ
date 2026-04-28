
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

int dr[8] = { 1, 2, 2, 1, -1, -2, -2, -1 };
int dc[8] = { 2, 1, -1, -2, -2, -1, 1, 2 };

typedef struct Node {
	int r;
	int c;
	int cnt;
}Node;


int bfs(int i, Node start, Node goal) {
	bool visited[300][300] = {};
	queue<Node> q;

	if (start.r == goal.r && start.c == goal.c) return 0;

	start.cnt = 0;
	q.push(start);
	visited[start.r][start.c] = true;

	while (!q.empty()) {
		Node v = q.front();
		q.pop();

		for (int n = 0; n < 8; n++) {
			int nr = v.r + dr[n];
			int nc = v.c + dc[n];

			if (nr < 0 || nr >= i || nc < 0 || nc >= i) continue;

			if (nr == goal.r && nc == goal.c) return v.cnt + 1	;

			if (!visited[nr][nc]) {
				q.push({ nr, nc, v.cnt + 1 });
				visited[nr][nc] = true;
			}
		}
	}
	return -1;
}

int main(void) {
	ios::sync_with_stdio(false); cin.tie(nullptr);

	int t;
	cin >> t;
	while (t--) {
		int i;
		Node start, goal;

		cin >> i;
		cin >> start.c >> start.r;
		cin >> goal.c >> goal.r;

		cout << bfs(i, start, goal) << '\n';
	}
	return 0;
}
