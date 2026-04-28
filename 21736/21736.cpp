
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

int n, m;
char mp[600][601];
bool visited[600][600];

int dr[4] = { 1, -1 ,0 ,0 };
int dc[4] = { 0, 0, 1, -1 };

int bfs(Node start) {
	queue<Node> q;
	visited[start.r][start.c] = true;
	q.push(start);

	int ans = 0;

	while (!q.empty()) {
		Node v = q.front();
		q.pop();

		for (int i = 0; i < 4; i++) {
			int nr = v.r + dr[i];
			int nc = v.c + dc[i];

			if (nr < 0 || nr >= n || nc < 0 || nc >= m) continue;

			if (mp[nr][nc] != 'X' && !visited[nr][nc]) {
				visited[nr][nc] = true;
				q.push({ nr, nc });
				if (mp[nr][nc] == 'P') ans++;
			}
		}
	}
	return ans;
}

int main(void) {
	ios::sync_with_stdio(false); cin.tie(nullptr);

	cin >> n >> m;

	Node start;
	for (int r = 0; r < n; r++) {
		cin >> mp[r];
		for (int c = 0; c < m; c++) {
			if (mp[r][c] == 'I') start = { r,c };
		}
	}
	int ans = bfs(start);
	if (ans == 0) cout << "TT" << '\n';
	else cout << ans << '\n';
	return 0;
}
