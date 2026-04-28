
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
#include <climits>

using namespace std;

typedef struct Node {
	int r;
	int c;
	int cnt;
}Node;

int area[100][100];
bool visited[100][100];
int islandNum[100][100];

int dr[4] = { 1, -1 ,0, 0 };
int dc[4] = { 0, 0, 1, -1 };

void labelIsland(int n, pair<int, int> start, int num) {
	queue<pair<int, int>> q;

	visited[start.first][start.second] = true;
	islandNum[start.first][start.second] = num;
	q.push({ start.first, start.second });

	while (!q.empty()) {
		int r = q.front().first;
		int c = q.front().second;
		q.pop();

		for (int i = 0; i < 4; i++) {
			int nr = r + dr[i];
			int nc = c + dc[i];

			if (nr < 0 || nr >= n || nc < 0 || nc >= n) continue;

			if (!visited[nr][nc] && area[nr][nc] == 1) {
				q.push({ nr, nc });
				visited[nr][nc] = true;
				islandNum[nr][nc] = num;
			}
		}
	}
}

void initVisited(int n) {
	for (int r = 0; r < n; r++) {
		for (int c = 0; c < n; c++) {
			visited[r][c] = false;
		}
	}
}

int bfs(int n, Node start) {
	queue<Node> q;
	bool seavisited[100][100] = {};

	q.push(start);
	visited[start.r][start.c] = true;

	int startNum = islandNum[start.r][start.c];

	while (!q.empty()) {
		Node v = q.front();
		q.pop();

		for (int i = 0; i < 4; i++) {
			int nr = v.r + dr[i];
			int nc = v.c + dc[i];

			if (nr < 0 || nr >= n || nc < 0 || nc >= n) continue;

			if (area[nr][nc] == 0 && !seavisited[nr][nc]) {
				q.push({ nr, nc, v.cnt + 1 });
				seavisited[nr][nc] = true;
			}
			else if (area[nr][nc] == 1 && startNum != islandNum[nr][nc]) {
				return v.cnt;
			}
		}
	}
	return INT_MAX;
}

int main(void) {
	ios::sync_with_stdio(false); cin.tie(nullptr);

	int n;
	cin >> n;

	for (int r = 0; r < n; r++) {
		for (int c = 0; c < n; c++) {
			cin >> area[r][c];
		}
	}

	int num = 1;
	for (int r = 0; r < n; r++) {
		for (int c = 0; c < n; c++) {

			if (!visited[r][c] && area[r][c] == 1) {
				labelIsland(n, { r, c }, num);
				num++;
			}
		}
	}

	initVisited(n);

	int minCnt = INT_MAX;
	for (int r = 0; r < n; r++) {
		for (int c = 0; c < n; c++) {
			if (area[r][c] == 1) {
				minCnt = min(minCnt, bfs(n, { r, c, 0 }));
			}
		}
	}
	cout << minCnt << '\n';
	return 0;
}
