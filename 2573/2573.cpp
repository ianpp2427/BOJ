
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
#include <iomanip>
using namespace std;

typedef struct Node {
	int r;
	int c;
}Node;

int sea[300][300];
int melted[300][300];
bool visited[300][300];

int dr[4] = { 1, -1, 0, 0 };
int dc[4] = { 0, 0, 1, -1 };

void meltingIce(int n, int m, int year) {
	for (int r = 0; r < n; r++) {
		for (int c = 0; c < m; c++) {
			if (sea[r][c] > 0) {
				for (int i = 0; i < 4; i++) {
					int nr = r + dr[i];
					int nc = c + dc[i];

					if (nr < 0 || nr >= n || nc < 0 || nc >= m) continue;

					if (sea[nr][nc] == 0 && melted[nr][nc] < year) {
						sea[r][c] -= 1;
					}

					if (sea[r][c] == 0) {
						melted[r][c] = year;
						break;
					}
				}
			}
		}
	}
}

void bfs(int n, int m, Node start) {
	queue<Node> q;

	q.push(start);
	visited[start.r][start.c] = true;

	while (!q.empty()) {
		Node v = q.front();
		q.pop();

		for (int i = 0; i < 4; i++) {
			int nr = v.r + dr[i];
			int nc = v.c + dc[i];

			if (nr < 0 || nr >= n || nc < 0 || nc >= m) continue;

			if (!visited[nr][nc] && sea[nr][nc] > 0) {
				q.push({ nr, nc });
				visited[nr][nc] = true;
			}
		}
	}
}

int main(void) {
	ios::sync_with_stdio(false); cin.tie(nullptr);

	int n, m;
	cin >> n >> m;

	for (int r = 0; r < n; r++) {
		for (int c = 0; c < m; c++) {
			cin >> sea[r][c];
		}
	}
	int cnt;
	int year = 1;

	while (true) {

		meltingIce(n, m, year);
		cnt = 0;

		for (int r = 0; r < n; r++) {
			for (int c = 0; c < m; c++) {
				if (!visited[r][c] && sea[r][c] > 0) {
					bfs(n, m, { r, c });
					cnt++;
				}
			}
		}

		if (cnt >= 2) break;
		else if (cnt == 0) {
			year = 0;
			break;
		}

		for (int r = 0; r < n; r++) {
			for (int c = 0; c < m; c++) {
				visited[r][c] = false;
			}
		}
		year++;

	}
	cout << year << '\n';
	return 0;
}
