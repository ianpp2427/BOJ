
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

vector<int> graph[100 + 1];
bool visited[100 + 1];

int ans;

void dfs(int v) {
	visited[v] = true;

	for (int next : graph[v]) {
		if (!visited[next]) {
			dfs(next);
			ans++;
		}
	}
}

int main(void) {
	ios::sync_with_stdio(false); cin.tie(nullptr);

	int n, m;
	cin >> n >> m;
	while (m--) {
		int a, b;
		cin >> a;
		cin >> b;
		graph[a].push_back(b);
		graph[b].push_back(a);
	}
	dfs(1);
	cout << ans << '\n';
	return 0;
}
