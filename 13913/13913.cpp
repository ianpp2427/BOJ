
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
	int p;
	int cnt;
}Node;

void bfs(Node start, Node goal) {
	queue<Node> q;
	bool visited[150000] = {};
	int parent[150000] = { 0 };

	q.push(start);
	visited[start.p] = true;
	parent[start.p] = -1;

	while (!q.empty()) {
		Node v = q.front();
		q.pop();

		if (v.p == goal.p) {
			cout << v.cnt << '\n';
			vector<int> path;
			while (v.p != -1) {
				path.push_back(v.p);
				v.p = parent[v.p];
			}
			reverse(path.begin(), path.end());
			for (int ans : path) {
				cout << ans << ' ';
			}
			cout << '\n';
			return;
		}

		if (v.p > 0 && !visited[v.p - 1]) {
			q.push({ v.p - 1, v.cnt + 1 });
			visited[v.p - 1] = true;
			parent[v.p - 1] = v.p;
		}

		if (v.p < goal.p && !visited[v.p + 1]) {
			q.push({ v.p + 1, v.cnt + 1 });
			visited[v.p + 1] = true;
			parent[v.p + 1] = v.p;
		}

		if (v.p <= goal.p * 2 && v.p * 2 <= 100000 && !visited[v.p * 2]) {
			q.push({ v.p * 2, v.cnt + 1 });
			visited[v.p * 2] = true;
			parent[v.p * 2] = v.p;
		}
	}
}

int main(void) {
	ios::sync_with_stdio(false); cin.tie(nullptr);

	Node start, goal;
	cin >> start.p >> goal.p;
	start.cnt = 0;
	bfs(start, goal);
	return 0;
}
