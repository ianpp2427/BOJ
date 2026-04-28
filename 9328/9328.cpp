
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

char mp[100][101];
vector<Node> doors[26];
int keys[26] = { 0, };
bool visited[100][100];

int dr[4] = { 1, -1, 0, 0 };
int dc[4] = { 0, 0, 1, -1 };

int bfs(int h, int w, Node start) {
	queue<Node> q;

	visited[start.r][start.c] = true;
	q.push({ start.r, start.c });

	int ans = 0;

	while (!q.empty()) {
		Node v = q.front();
		q.pop();

		for (int i = 0; i < 4; i++) {
			int nr = v.r + dr[i];
			int nc = v.c + dc[i];

			if (nr < 0 || nr >= h || nc < 0 || nc >= w) continue;

			if (mp[nr][nc] == '.' && !visited[nr][nc]) {
				visited[nr][nc] = true;
				q.push({ nr, nc });
			}
			else if (isalpha(mp[nr][nc]) && !visited[nr][nc]) {
				if (mp[nr][nc] >= 'a' && mp[nr][nc] <= 'z') {
					int idx = mp[nr][nc] - 'a';
					keys[idx] = 1;
					visited[nr][nc] = true;
					q.push({ nr, nc });

					for (Node door : doors[idx]) {
						if (!visited[door.r][door.c]) {
							visited[door.r][door.c] = true;
							q.push(door);
						}
					}
				}
				else {
					int idx = mp[nr][nc] - 'A';
					if (keys[idx] == 1) {
						visited[nr][nc] = true;
						q.push({ nr, nc });
					}
					else {
						doors[idx].push_back({ nr, nc });
					}
				}
			}
			else if (mp[nr][nc] == '$' && !visited[nr][nc]) {
				visited[nr][nc] = true;
				q.push({ nr, nc });
				ans++;
			}
		}
	}
	return ans;
}

void initVisited(int h, int w) {
	for (int r = 0; r < h; r++) {
		for (int c = 0; c < w; c++) {
			visited[r][c] = false;
		}
	}
}

int main(void) {
	ios::sync_with_stdio(false); cin.tie(nullptr);
	int t;
	cin >> t;
	while (t--) {
		int h, w;
		cin >> h >> w;

		for (int i = 0; i < 26; i++) {
			doors[i].clear();
		}
		fill(keys, keys + 26, 0);
		for (int r = 0; r < h; r++) {
			cin >> mp[r];
			for (int c = 0; c < w; c++) {
				if ((r != 0 && r != h - 1) && (c != 0 && c != w - 1)) continue;

				if (isalpha(mp[r][c])) {
					if (mp[r][c] >= 'a' && mp[r][c] <= 'z') keys[mp[r][c] - 'a'] = 1;
					else doors[mp[r][c] - 'A'].push_back({ r, c });
				}
			}
		}
		string tmp;
		cin >> tmp;
		if (tmp != "0") {
			for (char key : tmp) keys[key - 'a'] = 1;
		}

		int ans = 0;
		for (int r = 0; r < h; r++) {
			for (int c = 0; c < w; c++) {
				if ((r != 0 && r != h - 1) && (c != 0 && c != w - 1)) continue;

				if (mp[r][c] == '.' && !visited[r][c]) ans += bfs(h, w, { r, c });
				else if (mp[r][c] == '$' && !visited[r][c]) ans += bfs(h, w, { r, c }) + 1;
				else if (mp[r][c] >= 'A' && mp[r][c] <= 'Z' && !visited[r][c] && keys[mp[r][c] - 'A'] == 1) ans += bfs(h, w, { r, c });
				else if (mp[r][c] >= 'a' && mp[r][c] <= 'z' && !visited[r][c]) {
					keys[mp[r][c] - 'a'] = 1;
					ans += bfs(h, w, { r, c });
				}
			}
		}
		cout << ans << '\n';
		initVisited(h, w);
	}
	return 0;
}
