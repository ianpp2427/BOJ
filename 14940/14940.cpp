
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

int n, m;

int dist[1000][1001];
int mp[1000][1001];
bool visited[1000][1001];

int dr[4] = { 1, -1, 0, 0 };
int dc[4] = { 0, 0, 1, -1 };

void bfs(Node start) {
	queue<Node> q;

	visited[start.r][start.c] = true;
	q.push(start);

	while (!q.empty()) {
		Node v = q.front();
		q.pop();

		for (int i = 0; i < 4; i++) {
			int nr = v.r + dr[i];
			int nc = v.c + dc[i];

			if (nr < 0 || nr >= n || nc < 0 || nc >= m) continue;

			if (!visited[nr][nc] && mp[nr][nc] == 1) {
				visited[nr][nc] = true;
				q.push({ nr, nc, v.cnt + 1});
				dist[nr][nc] = v.cnt + 1;
			}
		}
	}
}

int main(void) {
	ios::sync_with_stdio(false); cin.tie(nullptr);

	Node start;
	cin >> n >> m;


	for (int r = 0; r < n; r++) {
		for (int c = 0; c < m; c++) {
			cin >> mp[r][c];
			dist[r][c] = (mp[r][c] == 1 ? -1 : 0);
			if (mp[r][c] == 2) {
				start = { r, c };
			}
		}
	}

	bfs(start);

	for (int r = 0; r < n; r++) {
		for (int c = 0; c < m; c++) {
			cout << dist[r][c] << ' ';
		}
		cout << '\n';
	}

	return 0;
}
