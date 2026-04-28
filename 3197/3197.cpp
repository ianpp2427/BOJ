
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

char mp[1500][1500];
vector<pair<int, int>> swans;
bool visited[1500][1500];
bool swanVisited[1500][1500];
queue<Node> moving;
queue<Node> melting;

int dr[4] = { 1, -1 ,0, 0 };
int dc[4] = { 0, 0, 1, -1 };

int R, C;
int ans;

void water(Node start) {
	queue<Node> q;

	visited[start.r][start.c] = true;
	q.push({ start.r, start.c });

	while (!q.empty()) {
		Node v = q.front();
		q.pop();

		for (int i = 0; i < 4; i++) {
			int nr = v.r + dr[i];
			int nc = v.c + dc[i];

			if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;

			if (mp[nr][nc] == '.' && !visited[nr][nc]) {
				visited[nr][nc] = true;
				q.push({ nr, nc });
			}
			else if (mp[nr][nc] == 'X' && !visited[nr][nc]) {
				melting.push({ nr, nc });
				visited[nr][nc] = true;
			}
		}
	}
}

void melt() {
	int size = melting.size();
	while (size--) {
		Node v = melting.front();
		melting.pop();
		mp[v.r][v.c] = '.';


		for (int i = 0; i < 4; i++) {
			int nr = v.r + dr[i];
			int nc = v.c + dc[i];

			if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;

			if (mp[nr][nc] == 'X' && !visited[nr][nc]) {
				melting.push({ nr, nc });
				visited[nr][nc] = true;
			}
		}
	}
}

bool firstSearch(Node start) {
	queue<Node> q;

	swanVisited[start.r][start.c] = true;
	q.push(start);

	while (!q.empty()) {
		Node v = q.front();
		q.pop();

		for (int i = 0; i < 4; i++) {
			int nr = v.r + dr[i];
			int nc = v.c + dc[i];

			if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;

			if (!swanVisited[nr][nc] && mp[nr][nc] == '.') {
				q.push({ nr, nc });
				swanVisited[nr][nc] = true;
			}
			else if (!swanVisited[nr][nc] && mp[nr][nc] == 'X') {
				moving.push({ nr, nc });
				swanVisited[nr][nc] = true;
			}
			else if (!swanVisited[nr][nc] && mp[nr][nc] == 'L') return true;
		}
	}
	return false;
}

bool move() {
	queue<Node> q = moving;

	int size = moving.size();
	while (!moving.empty()) {
		moving.pop();
	}
	
	while (!q.empty()) {
		Node v = q.front();
		q.pop();
		for (int i = 0; i < 4; i++) {
			int nr = v.r + dr[i];
			int nc = v.c + dc[i];

			if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;

			if (mp[nr][nc] != 'X' && !swanVisited[nr][nc]) {
				if (mp[nr][nc] == 'L') {
					return true;
				}
				q.push({ nr, nc });
				swanVisited[nr][nc] = true;
			}
			else if (mp[nr][nc] == 'X' && !swanVisited[nr][nc]) {
				swanVisited[nr][nc] = true;
				moving.push({ nr, nc });
			}
		}
	}
	return false;
}

int main(void) {
	ios::sync_with_stdio(false); cin.tie(nullptr);

	cin >> R >> C;
	for (int r = 0; r < R; r++) {
		cin >> mp[r];
		for (int c = 0; c < C; c++) {
			if (mp[r][c] == 'L') swans.push_back({ r, c });
		}
	}

	for (int r = 0; r < R; r++) {
		for (int c = 0; c < C; c++) {
			if (mp[r][c] != 'X' && !visited[r][c]) water({ r, c });
		}
	}

	if (!firstSearch({ swans[0].first, swans[0].second })) {
		while (true) {
			melt();
			ans++;
			if (move()) break;	
		}
	}
	cout << ans << '\n';
	return 0;
}
