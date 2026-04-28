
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
#include <deque>
#include <climits>
using namespace std;

typedef struct Node {
	int value;
	int cnt;
}Node;

int bfs(Node start, Node goal) {
	deque<Node> dp;
	int visited[100003];
	fill(visited, visited + 100003, INT_MAX);
	
	dp.push_back(start);
	visited[start.value] = start.cnt;
	int ans = INT_MAX;

	while (!dp.empty()) {
		Node v = dp.front();
		dp.pop_front();

		if (v.cnt > visited[v.value]) continue;

		if (goal.value == v.value) {
			ans = min(ans, v.cnt);
			if (ans < v.cnt) break;
		}

		if (v.value < goal.value * 2 && v.value * 2 < 100005 && visited[v.value * 2] > v.cnt) {
			dp.push_front({ v.value * 2, v.cnt });
			visited[v.value * 2] = v.cnt;
		}
		if (v.value < goal.value && visited[v.value + 1] > v.cnt + 1) {
			dp.push_back({ v.value + 1, v.cnt + 1 });
			visited[v.value + 1] = v.cnt + 1;
		}
		if (v.value > 0 && visited[v.value - 1] > v.cnt + 1) {
			dp.push_back({ v.value - 1, v.cnt + 1 });
			visited[v.value - 1] = v.cnt + 1;
		}
	}
	return ans;
}

int main(void) {
	ios::sync_with_stdio(false); cin.tie(nullptr);

	Node start, goal;
	start.cnt = 0;
	cin >> start.value >> goal.value;
	cout << bfs(start, goal) << '\n';

	return 0;
}
