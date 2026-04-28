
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
	int broke;
	int day;
	int cnt;
}Node;

int arr[1000][1000];
bool visited[1000][1000][11];

int dr[4] = { 1, -1, 0, 0 };
int dc[4] = { 0, 0, 1, -1 };

int bfs(int m, int n, int k) {
	if (m == 1 && n == 1) return 1;

	queue<Node> q;
	q.push({ 0, 0, 0, 1, 1 });

	while (!q.empty()) {
		Node v = q.front();
		q.pop();

		if (v.r == m - 1 && v.c == n - 1) return v.cnt;

		for (int i = 0; i < 4; i++) {
			int nr = v.r + dr[i];
			int nc = v.c + dc[i];

			if (nr < 0 || nr >= m || nc < 0 || nc >= n) continue;

			if (arr[nr][nc] == 0 && !visited[nr][nc][v.broke]) {
				q.push({ nr, nc, v.broke, (v.day == 1 ? 0 : 1), v.cnt + 1 });
				fill(visited[nr][nc] + v.broke, visited[nr][nc] + 11, true);
			}
			else if (arr[nr][nc] == 1 && v.broke < k && !visited[nr][nc][v.broke + 1]) {
				if (v.day == 1) {
					q.push({ nr, nc, v.broke + 1, 0, v.cnt + 1 });
					fill(visited[nr][nc] + v.broke + 1, visited[nr][nc] + 11, v.cnt + 1);
				}
				else q.push({ v.r, v.c, v.broke, 1, v.cnt + 1 });
			}
		}
	}

	return -1;
}


int main(void) {
	ios::sync_with_stdio(false); cin.tie(nullptr);

	int m, n, k;
	cin >> m >> n >> k;

	for (int r = 0; r < m; r++) {
		string tmp;
		cin >> tmp;
		for (int c = 0; c < n; c++) {
			arr[r][c] = tmp[c] - '0';
		}
	}

	cout << bfs(m, n, k) << '\n';
	return 0;
}
