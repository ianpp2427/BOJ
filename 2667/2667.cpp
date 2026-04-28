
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

bool visited[25][25];

int dr[4] = { 1, -1, 0, 0 };
int dc[4] = { 0, 0, 1, -1 };

int bfs(int n, pair<int, int> start) {
	queue<pair<int, int>> q;
	int s = 1;

	q.push(start);
	visited[start.first][start.second] = false;

	while (!q.empty()) {
		pair<int, int> v = q.front();
		q.pop();

		for (int i = 0; i < 4; i++) {
			int nr = v.first + dr[i];
			int nc = v.second + dc[i];

			if (nr < 0 || nr >= n || nc < 0 || nc >= n) continue;

			if (visited[nr][nc]) {
				q.push({ nr, nc });
				visited[nr][nc] = false;
				s++;
			}
		}
	}
	return s;
}

int main(void) {
	ios::sync_with_stdio(false); cin.tie(nullptr);

	int n;
	cin >> n;

	for (int r = 0; r < n; r++) {
		string tmp;
		cin >> tmp;
		for (int c = 0; c < n; c++) {
			if (tmp[c] == '1') visited[r][c] = true;
		}
	}

	int cnt = 0;
	vector<int> v;
	for (int r = 0; r < n; r++) {
		for (int c = 0; c < n; c++) {
			if (visited[r][c]) {
				v.push_back(bfs(n, { r, c }));
				cnt++;
			}
		}
	}

	sort(v.begin(), v.end());

	cout << cnt << '\n';
	for (int i = 0; i < v.size(); i++) {
		cout << v[i] << '\n';
	}

	return 0;
}
