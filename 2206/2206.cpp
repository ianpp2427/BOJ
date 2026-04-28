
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
	bool broke;
	int cnt;
}Node;

int arr[1000][1000];
bool falseVisited[1000][1000];
bool trueVisited[1000][1000];

int dr[4] = { 1, -1, 0, 0 };
int dc[4] = { 0, 0, 1, -1 };

int bfs(int m, int n) {
	if (m == 1 && n == 1) return 1;

	queue<Node> q;

	q.push({ 0, 0, false, 1 });
	falseVisited[0][0] = true;
	trueVisited[0][0] = true;

	while (!q.empty()) {
		Node v = q.front();
		q.pop();

		for (int i = 0; i < 4; i++) {
			int nr = v.r + dr[i];
			int nc = v.c + dc[i];

			if (nr < 0 || nr >= m || nc < 0 || nc >= n) continue;

			if (nr == m - 1 && nc == n - 1) return v.cnt + 1;

			if (v.broke == false && !falseVisited[nr][nc]) {
				if (arr[nr][nc] == 0) {
					q.push({ nr, nc, v.broke, v.cnt + 1 });
					falseVisited[nr][nc] = true;
					trueVisited[nr][nc] = true;
				}
				else if (arr[nr][nc] == 1) {
					q.push({ nr, nc, true, v.cnt + 1 });
					trueVisited[nr][nc] = true;
				}
			}
			else if (v.broke == true && !trueVisited[nr][nc]) {
				if (arr[nr][nc] == 0) {
					q.push({ nr, nc, v.broke, v.cnt + 1 });
					trueVisited[nr][nc] = true;
				}
			}
		}
	}
	return -1;
}


int main(void) {
	ios::sync_with_stdio(false); cin.tie(nullptr);

	int m, n;
	cin >> m >> n;

	for (int r = 0; r < m; r++) {
		string tmp;
		cin >> tmp;
		for (int c = 0; c < n; c++) {
			arr[r][c] = tmp[c] - '0';
		}
	}

	cout << bfs(m, n) << '\n';
	return 0;
}
