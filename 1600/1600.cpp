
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

int chess[200][200];
bool visited[200][200][31];

int dr[12] = { 1, -1, 0, 0, 1, 2, 2, 1, -1, -2, -2, -1 };
int dc[12] = { 0, 0, 1, -1, 2, 1, -1, -2, -2, -1, 1, 2 };

int bfs(int k, int w, int h) {
	if (h == 1 && w == 1) return 0;
	queue<Node> q;

	fill(visited[0][0], visited[0][0] + 31, true);
	q.push({ 0, 0, 0, 0 });

	while (!q.empty()) {
		Node v = q.front();
		q.pop();

		for (int i = 0; i < 12; i++) {
			int nr = v.r + dr[i];
			int nc = v.c + dc[i];
			int nz = v.z;
			if (i >= 4) nz += 1;

			if (nr < 0 || nr >= w || nc < 0 || nc >= h) continue;

			if (i >= 4 && v.z >= k) continue;

			if (nr == w - 1 && nc == h - 1) return v.cnt + 1;

			if (chess[nr][nc] == 0 && !visited[nr][nc][nz]) {
				q.push({ nz, nr, nc, v.cnt + 1 });
				fill(visited[nr][nc] + nz, visited[nr][nc] + 31, true);
			}
		}
	}
	return -1;

}

int main(void) {
	ios::sync_with_stdio(false); cin.tie(nullptr);

	int k;
	cin >> k;

	int h, w;
	cin >> h >> w;

	for (int r = 0; r < w; r++) {
		for (int c = 0; c < h; c++) {
			cin >> chess[r][c];
		}
	}

	cout << bfs(k, w, h) << '\n';
	return 0;
}
