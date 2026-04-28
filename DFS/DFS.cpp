#include <iostream>
#include <string>
#include <vector>
#include <stack>
#include <queue>
#include <tuple>
#include <set>
#include <algorithm>
#include <cmath>
using namespace std;

vector<int> graph[1001];
bool visited[1001];

void dfs(int v) {
	visited[v] = true;
	cout << v << " ";

	for (int next : graph[v]) {
		if (!visited[next]) {
			dfs(next);
		}
	}
}

int main(void) {
	ios::sync_with_stdio(false); cin.tie(nullptr);

	int n, m;
	cin >> n >> m;

	for (int i = 0; i < m; i++) {
		int a, b;
		cin >> a >> b;
		graph[a].push_back(b);
		graph[b].push_back(a);
	}

	dfs(1);
}