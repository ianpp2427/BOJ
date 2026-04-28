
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

vector<int> graph[100001];
vector<int> ans[100001];
int cnt;
int MAX_CNT = 0;

void bfs(int start) {
	queue<int> q;
	bool visited[100001] = { };
	visited[start] = true;
	q.push(start);

	while (!q.empty()) {
		int v = q.front();
		q.pop();
		cnt++;

		for (int next : graph[v]) {
			if (!visited[next]) {
				q.push(next);
				visited[next] = true;
			}
		}
	}


}

int main(void) {
	ios::sync_with_stdio(false); cin.tie(nullptr);

	int n, m;
	cin >> n >> m;
	while (m--) {
		int a, b;
		cin >> a >> b;
		graph[b].push_back(a);
	}

	for (int i = 1; i <= n; i++) {
		cnt = 1;
		bfs(i);
		ans[cnt].push_back(i);
		MAX_CNT = max(MAX_CNT, cnt);
	}
	for (int next : ans[MAX_CNT]) {
		cout << next << ' ';
	}
	cout << '\n';
}
