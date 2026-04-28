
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
	int z;
	int r;
	int c;
	int cnt;
}Node;

char building[30][30][30];

int dz[6] = { 0, 0, 0, 0, 1, -1 };
int dr[6] = { 1, -1, 0, 0, 0, 0 };
int dc[6] = { 0, 0, 1, -1, 0, 0 };

int bfs(int L, int R, int C, Node start, Node goal) {
	queue<Node> q;
	bool visited[30][30][30] = {};

	visited[start.z][start.r][start.c] = true;
	q.push(start);

	while (!q.empty()) {
		Node v = q.front();
		q.pop();

		for (int i = 0; i < 6; i++) {
			int nz = v.z + dz[i];
			int nr = v.r + dr[i];
			int nc = v.c + dc[i];

			if (nz < 0 || nz >= L || nr < 0 || nr >= R || nc < 0 || nc >= C) continue;

			if (nz == goal.z && nr == goal.r && nc == goal.c) return v.cnt + 1;

			if (!visited[nz][nr][nc] && building[nz][nr][nc] == '.') {
				q.push({ nz, nr, nc, v.cnt + 1 });
				visited[nz][nr][nc] = true;
			}
		}
	}
	return -1;
}

int main(void) {
	ios::sync_with_stdio(false); cin.tie(nullptr);
	int L, R, C;
	int ans;
	Node start, goal;

	while (true) {
		cin >> L >> R >> C;
		if (L == 0 && R == 0 && C == 0) break;
		for (int z = 0; z < L; z++) {
			for (int r = 0; r < R; r++) {
				for (int c = 0; c < C; c++) {
					cin >> building[z][r][c];
					if (building[z][r][c] == 'S') start = { z, r, c, 0 };
					if (building[z][r][c] == 'E') goal = { z, r, c, 0 };
				}
			}
		}
		ans = bfs(L, R, C, start, goal);
		if (ans == -1) cout << "Trapped!" << '\n';
		else cout << "Escaped in " << ans << " minute(s)." << '\n';
	}
	return 0;
}
