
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
	bool connected;
}Node;

bool Possibility[100][100];
Node Parent[100][100];
bool isTurnedOn[100][100];
bool visited[100][100];
vector<vector<vector<Node>>> v;

int dr[4] = { 1, -1 ,0 ,0 };
int dc[4] = { 0, 0, 1, -1 };

void bfs(int n) {
	queue<Node> q;

	q.push({ 0, 0 });
	visited[0][0] = true;
	isTurnedOn[0][0] = true;

	int size = v[0][0].size();
	for (int i = 0; i < size; i++) {
		isTurnedOn[v[0][0][i].r][v[0][0][i].c] = true;
	}
	
	while (!q.empty()) {
		Node front = q.front();
		q.pop();

		size = v[front.r][front.c].size();
		for (int i = 0; i < size; i++) {
			int r = v[front.r][front.c][i].r;
			int c = v[front.r][front.c][i].c;
			isTurnedOn[r][c] = true;
			if (Parent[r][c].connected) {
				q.push({ Parent[r][c].r, Parent[r][c].c });
				Parent[r][c].connected = false;
			}
		}

		for (int i = 0; i < 4; i++) {
			int nr = front.r + dr[i];
			int nc = front.c + dc[i];

			if (nr < 0 || nr >= n || nc < 0 || nc >= n) continue;

			if (!visited[nr][nc] && isTurnedOn[nr][nc]) {
				q.push({ nr, nc });
				visited[nr][nc] = true;
			}
			else if (Possibility[nr][nc] && !isTurnedOn[nr][nc]) {
				Parent[nr][nc] = { front.r, front.c, true };
				Possibility[nr][nc] = false;
			}
		}
	}
}

int main(void) {
	ios::sync_with_stdio(false); cin.tie(nullptr);

	int n, m;
	cin >> n >> m;

	v = vector<vector<vector<Node>>>(n, vector<vector<Node>>(n));

	while (m--) {
		int x, y, a, b;
		cin >> x >> y >> a >> b;
		v[y - 1][x - 1].push_back({ b - 1, a - 1 });
		Possibility[b - 1][a - 1] = true;
	}
	bfs(n);
	int ans = 0;
	for (int r = 0; r < n; r++) {
		for (int c = 0; c < n; c++) {
			if (isTurnedOn[r][c]) ans++;
		}
	}
	cout << ans << '\n';
	return 0;
}
