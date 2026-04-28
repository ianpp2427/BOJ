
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

char area[100][100];
bool visited1[100][100];
bool visited2[100][100];

int dr[4] = { 1, -1, 0, 0 };
int dc[4] = { 0, 0, 1, -1 };

int n;

void bfs1(pair<int, int> start) {
	queue<pair<int, int>> q;

	q.push(start);
	visited1[start.first][start.second] = true;

	while (!q.empty()) {
		pair<int, int> v = q.front();
		q.pop();

		int r = v.first;
		int c = v.second;

		for (int i = 0; i < 4; i++) {
			int nr = r + dr[i];
			int nc = c + dc[i];

			if (nr < 0 || nr >= n || nc < 0 || nc >= n) continue;

			if (!visited1[nr][nc] && area[nr][nc] == area[r][c]) {
				q.push({ nr, nc });
				visited1[nr][nc] = true;
			}
		}
	}
}


bool checkRGB(char rc, char nrnc) {
	if (rc == 'R' && (nrnc == 'R' || nrnc == 'G')) {
		return true;
	}
	if (rc == 'G' && (nrnc == 'R' || nrnc == 'G')) {
		return true;
	}
	if (rc == 'B' && nrnc == 'B') {
		return true;
	}
	return false;
}

void bfs2(pair<int, int> start) {
	queue<pair<int, int>> q;

	q.push(start);
	visited2[start.first][start.second];

	while (!q.empty()) {
		pair<int, int> v = q.front();
		q.pop();
		int r = v.first;
		int c = v.second;

		for (int i = 0; i < 4; i++) {
			int nr = r + dr[i];
			int nc = c + dc[i];

			if (nr < 0 || nr >= n || nc < 0 || nc >= n) continue;

			if (!visited2[nr][nc] && checkRGB(area[r][c], area[nr][nc])) {
				q.push({ nr, nc });
				visited2[nr][nc] = true;
			}
		}
	}
}



int main(void) {
	ios::sync_with_stdio(false); cin.tie(nullptr);

	cin >> n;

	for (int r = 0; r < n; r++) {
		for (int c = 0; c < n; c++) {
			cin >> area[r][c];
		}
	}

	int cnt = 0;

	for (int r = 0; r < n; r++) {
		for (int c = 0; c < n; c++) {
			if (!visited1[r][c]) {
				bfs1({ r, c });
				cnt++;
			}
		}
	}
	cout << cnt << ' ';

	cnt = 0;

	for (int r = 0; r < n; r++) {
		for (int c = 0; c < n; c++) {
			if (!visited2[r][c]) {
				bfs2({ r, c });
				cnt++;
			}
		}
	}
	cout << cnt << '\n';

	return 0;
}
