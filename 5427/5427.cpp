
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
	int cnt;
}Node;

char arr[1000][1000];

queue<Node> q;

int dr[4] = { 1, -1, 0, 0 };
int dc[4] = { 0, 0, 1, -1 };

int bfs(int h, int w, Node start) {
	bool visited[1000][1000] = {};
	visited[start.r][start.c] = true;
	q.push(start);

	while (!q.empty()) {

		Node v = q.front();
		q.pop();

		if ((arr[v.r][v.c] == '@') && (v.r == 0 || v.c == 0 || v.r == h - 1 || v.c == w - 1)) return v.cnt + 1;

		for (int i = 0; i < 4; i++) {
			int nr = v.r + dr[i];
			int nc = v.c + dc[i];

			if (nr < 0 || nr >= h || nc < 0 || nc >= w) continue;

			if (!visited[nr][nc] && arr[nr][nc] == '.') {
				arr[nr][nc] = arr[v.r][v.c];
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
		int w, h;
		Node start;

		cin >> w >> h;

		for (int r = 0; r < h; r++) {
			for (int c = 0; c < w; c++) {
				cin >> arr[r][c];

				if (arr[r][c] == '*') q.push({ r, c, 0 });

				else if (arr[r][c] == '@') {
					start.r = r;
					start.c = c;
					start.cnt = 0;
				}
			}
		}

		int tmp = bfs(h, w, start);
		if (tmp >= 0) cout << tmp << '\n';
		else cout << "IMPOSSIBLE\n";

		while (!q.empty()) q.pop();
	}
	return 0;
}
