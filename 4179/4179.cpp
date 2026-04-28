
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


queue<pair<int, int>> q;
char maze[1000][1000];
bool visited[1000][1000];

int dr[4] = { 1, -1, 0, 0 };
int dc[4] = { 0, 0, 1, -1 };

int n, m;

void bfs() {
	int day = 2;

	int size = q.size();
	
	while (!q.empty()) {
		if (size == 0) {
			size = q.size();
			day++;
		}

		pair<int, int> v = q.front();
		int r = v.first;
		int c = v.second;
		q.pop();
		visited[r][c] = true;

		for (int i = 0; i < 4; i++) {
			int nr = r + dr[i];
			int nc = c + dc[i];

			if (nr >= n || nr < 0 || nc >= m || nc < 0) continue;

			if (!visited[nr][nc] && maze[nr][nc] == '.') {
				maze[nr][nc] = maze[r][c];
				q.push({ nr, nc });
				visited[nr][nc] = true;

				if (maze[nr][nc] == 'J' && (nr == n - 1 || nr == 0 || nc == m - 1 || nc == 0)) {
					cout << day << '\n';
					return;
				}

			}
		}
		size--;

	}
	cout << "IMPOSSIBLE" << '\n';
}

int main(void) {
	ios::sync_with_stdio(false); cin.tie(nullptr);

	cin >> n >> m;
	pair<int, int> start;

	for (int i = 0; i < n; i++) {
		for (int j = 0; j < m; j++) {
			char tmp;
			cin >> tmp;
			maze[i][j] = tmp;
			if (tmp == 'F') q.push({ i, j });
			else if (tmp == 'J') {
				if (i == 0 || i == n - 1 || j == 0 || j == m - 1) {
					cout << 1 << '\n';
					return 0;
				}
				start = { i, j };
			}
		}
	}
	q.push(start);
	bfs();
	return 0;

}