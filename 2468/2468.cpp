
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

typedef struct Node {
	int r;
	int c;
}Node;

int area[100][100];
bool visited[100][100];

int dr[4] = { 1, -1, 0, 0 };
int dc[4] = { 0, 0, 1, -1 };

void bfs(int n, int h, Node start) {
	queue<Node> q;

	q.push(start);
	visited[start.r][start.c] = true;

	while (!q.empty()) {
		Node v = q.front();
		q.pop();

		for (int i = 0; i < 4; i++) {
			int nr = v.r + dr[i];
			int nc = v.c + dc[i];

			if (nr < 0 || nr >= n || nc < 0 || nc >= n) continue;

			if (!visited[nr][nc] && area[nr][nc] > h) {
				visited[nr][nc] = true;
				q.push({ nr, nc });
			}
		}
	}
}

void initVisited(int n) {
	for (int r = 0; r < n; r++) {
		for (int c = 0; c < n; c++) {
			visited[r][c] = false;
		}
	}
}

int main(void) {
	ios::sync_with_stdio(false); cin.tie(nullptr);

	int n;
	cin >> n;

	int m = 0;

	for (int r = 0; r < n; r++) {
		for (int c = 0; c < n; c++) {
			cin >> area[r][c];
			m = max(m, area[r][c]);
		}
	}

	int ans = 0;
	for (int h = 0; h <= m; h++) {
		initVisited(n);

		int num = 0;
		for (int r = 0; r < n; r++) {
			for (int c = 0; c < n; c++) {
				if (!visited[r][c] && area[r][c] > h) {
					num++;
					bfs(n, h, { r, c });
				}
			}
		}
		ans = max(ans, num);
	}
	cout << ans << '\n';
	return 0;
}
