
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
	int floor;
	int cnt;
}Node;

bool checkIndex(int f, int nf) {
	if (nf < 1 || nf > f) return false;
	return true;
}


int bfs(int f, int start, int goal, int up, int down) {
	if (start == goal) return 0;

	bool* visited = new bool[f + 1]();

	queue<Node> q;

	q.push({ start, 0 });
	visited[start] = true;

	while (!q.empty()) {
		Node v = q.front();
		q.pop();

		int nf = v.floor + up;
		if (v.floor < goal + down && checkIndex(f, nf) == true && !visited[nf]) {
			if (nf == goal) return v.cnt + 1;
			q.push({ nf, v.cnt + 1 });
			visited[nf] = true;
		}
		nf = v.floor - down;
		if (v.floor > goal - up && checkIndex(f, nf) == true && !visited[v.floor - down]) {
			if (nf == goal) return v.cnt + 1;
			q.push({ v.floor - down, v.cnt + 1 });
			visited[v.floor - down] = true;
		}
	}
	return -1;
}

int main(void) {
	ios::sync_with_stdio(false); cin.tie(nullptr);

	int f, s, g, u, d;
	cin >> f >> s >> g >> u >> d;

	int ans = bfs(f, s, g, u, d);
	if (ans == -1) cout << "use the stairs" << '\n';
	else cout << ans << '\n';

	return 0;
}
