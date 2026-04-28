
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

bool visited[50][50];

int dr[4] = { 1, -1, 0, 0 };
int dc[4] = { 0, 0, 1, -1 };

int farm[50][50];

int m, n, k;

void bfs(pair<int, int> start) {
	queue<pair<int, int>> q;

	q.push(start);
	visited[start.first][start.second] = true;

	while (!q.empty()) {
		pair<int, int> v = q.front();
		q.pop();

		int r = v.first;
		int c = v.second;

		for (int i = 0; i < 4; i++) {
			int nr = r + dr[i];
			int nc = c + dc[i];

			if (nr < 0 || nr >= n || nc < 0 || nc >= m) continue;

			if (!visited[nr][nc] && farm[nr][nc] == 1) {
				q.push({ nr, nc });
				visited[nr][nc] = true;
			}
		}
	}
}

void clearFarm() {
	for (int i = 0; i < 50; i++) {
		for (int j = 0; j < 50; j++) {
			farm[i][j] = 0;
			visited[i][j] = false;
		}
	}
}

int main(void) {
	ios::sync_with_stdio(false); cin.tie(nullptr);

	int T;
	cin >> T;
	for (int i = 0; i < T; i++) {
		clearFarm();
		cin >> m >> n >> k;
		
		for (int j = 0; j < k; j++) {
			int x, y;
			cin >> x >> y;
			farm[y][x] = 1;
		}

		int cnt = 0;

		for (int r = 0; r < n; r++) {
			for (int c = 0; c < m; c++) {
				if (farm[r][c] == 1 && !visited[r][c]) {
					cnt++;
					bfs({ r, c });
				}
			}
		}
		cout << cnt << '\n';
	}
	return 0;
}