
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

bool visited[150000];

int main(void) {
	ios::sync_with_stdio(false); cin.tie(nullptr);

	int n, k;
	cin >> n >> k;

	queue<int> q;
	q.push(n);
	
	int size = q.size();
	int sec = 0;

	while (true) {
		int v = q.front();

		if (size == 0) {
			size = q.size();
			sec++;
		}

		if (v == k) break;

		q.pop();

		if (v > 0 && !visited[v - 1]) {
			q.push(v - 1);
			visited[v - 1] = true;
		}
		if (v < k && !visited[v + 1]) {
			q.push(v + 1);
			visited[v + 1] = true;
		}
		if (2 * v < 150000 && !visited[2 * v]) {
			q.push(v * 2);
			visited[2 * v] = true;
		}

		size--;
	}
	cout << sec << '\n';
	return 0;
}