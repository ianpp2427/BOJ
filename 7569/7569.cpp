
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
}Node;

int box[100][100][100];
bool visited[100][100][100];
queue<Node> q;

int dz[6] = { 0, 0, 0, 0, 1, -1 };
int dr[6] = { 1, -1, 0, 0, 0, 0 };
int dc[6] = { 0, 0, 1, -1, 0, 0 };

int m, n, h;
int hour;

void bfs() {
	int size = q.size();

	while (!q.empty()) {

		if (size == 0) {
			size = q.size();
			hour++;
		}

		Node v = q.front();
		q.pop();
		int z = v.z;
		int r = v.r;
		int c = v.c;

		for (int i = 0; i < 6; i++) {
			int nz = z + dz[i];
			int nr = r + dr[i];
			int nc = c + dc[i];

			if (nz < 0 || nz >= h || nr < 0 || nr >= n || nc < 0 || nc >= m) continue;

			if (!visited[nz][nr][nc] && box[nz][nr][nc] == 0) {
				q.push({ nz, nr, nc });
				visited[nz][nr][nc] = true;
			}
		}
		size--;
	}
}

int main(void) {
	ios::sync_with_stdio(false); cin.tie(nullptr);

	cin >> m >> n >> h;

	for (int z = 0; z < h; z++) {
		for (int r = 0; r < n; r++) {
			for (int c = 0; c < m; c++) {
				cin >> box[z][r][c];
				if (box[z][r][c] == 1) {
					q.push({ z, r, c });
				}
			}
		}
	}
	bfs();
	for (int z = 0; z < h; z++) {
		for (int r = 0; r < n; r++) {
			for (int c = 0; c < m; c++) {
				if (box[z][r][c] == 0 && !visited[z][r][c]) {
					hour = -1;
				}
			}
		}
	}

	cout << hour << '\n';
	return 0;
}
