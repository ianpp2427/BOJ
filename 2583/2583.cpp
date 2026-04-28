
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

bool visited[100][100];

int dr[4] = { 1, -1, 0, 0 };
int dc[4] = { 0, 0, 1, -1 };

int bfs(int m, int n, pair<int, int> start) {
	queue<pair<int, int>> q;
	q.push(start);
	visited[start.first][start.second] = true;
	int s = 1;

	while (!q.empty()) {
		pair<int, int> v = q.front();
		q.pop();

		for (int i = 0; i < 4; i++) {
			int nr = v.first + dr[i];
			int nc = v.second + dc[i];

			if (nr < 0 || nr >= m || nc < 0 || nc >= n) continue;

			if (!visited[nr][nc]) {
				q.push({ nr, nc });
				s++;
				visited[nr][nc] = true;
			}
		}
	}
	return s;
}

int main(void) {
	ios::sync_with_stdio(false); cin.tie(nullptr);

	int m, n, k;
	cin >> m >> n >> k;

	while (k--) {
		int r1, c1, r2, c2;
		cin >> c1 >> r1 >> c2 >> r2;

		for (int r = r1; r < r2; r++) {
			for (int c = c1; c < c2; c++) {
				visited[r][c] = true;
			}
		}
	}

	vector<int> v;
	int cnt = 0;

	for (int r = 0; r < m; r++) {
		for (int c = 0; c < n; c++) {
			if (!visited[r][c]) {
				v.push_back(bfs(m, n, { r, c }));
				cnt++;
			}
		}
	}

	sort(v.begin(), v.end());

	cout << cnt << '\n';
	for (int i = 0; i < v.size(); i++) {
		cout << v[i] << ' ';
	}
	return 0;
}
