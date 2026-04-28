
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

int CanArr[10];
char World[1000][1000];
vector<queue<Node>> qs(10);
bool Visited[1000][1000];

int dr[4] = { 1, -1, 0, 0 };
int dc[4] = { 0, 0, 1, -1 };

bool isFinished(int p) {
	for (int i = 1; i <= p; i++) {
		if (!qs[i].empty()) return false;
	}
	return true;
}

void bfs(int n, int m, int p) {
	int idx = 1;
	while (!isFinished(p)) {
		queue<Node>& q = qs[idx];
		if (q.empty()) {
			idx += 1;
			if (idx > p) idx = 1;
			continue;
		}
		for (int i = 0; i < CanArr[idx]; i++) {
			if (q.empty()) break;

			int size = q.size();
			for (int j = 0; j < size; j++) {
				Node v = q.front();
				q.pop();

				for (int k = 0; k < 4; k++) {
					int nr = v.r + dr[k];
					int nc = v.c + dc[k];

					if (nr < 0 || nr >= n || nc < 0 || nc >= m) continue;

					if (!Visited[nr][nc] && World[nr][nc] == '.') {
						q.push({ nr, nc });
						Visited[nr][nc] = true;
						World[nr][nc] = World[v.r][v.c];
					}
				}	
			}
		}
		idx++;
		if (idx > p) idx = 1;
	}
}

int main(void) {
	ios::sync_with_stdio(false); cin.tie(nullptr);

	int n, m, p;
	cin >> n >> m >> p;

	for (int i = 1; i <= p; i++) {
		cin >> CanArr[i];
	}

	for (int r = 0; r < n; r++) {
		cin >> World[r];
		for (int c = 0; c < m; c++) {
			if (isdigit(World[r][c])) {
				qs[World[r][c] - '0'].push({r, c});
				Visited[r][c] = true;
			}
		}
	}
	bfs(n, m, p);

	int ansArr[10] = { 0, };
	for (int r = 0; r < n; r++) {
		for (int c = 0; c < m; c++) {
			if (isdigit(World[r][c])) {
				ansArr[World[r][c] - '0'] += 1;
			}
		}
	}
	for (int i = 1; i <= p; i++) {
		cout << ansArr[i] << ' ';
	}
	cout << '\n';
	return 0;
}
