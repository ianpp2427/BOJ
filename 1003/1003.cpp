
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

vector<pair<int, int>> ans(41);

int main(void) {
    ios::sync_with_stdio(false); cin.tie(nullptr);

    ans[0] = { 1, 0 };
    ans[1] = { 0, 1 };
    for (int i = 2; i <= 40; i++) {
        ans[i] = { ans[i - 1].first + ans[i - 2].first, ans[i - 1].second + ans[i - 2].second };
    }
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        cout << ans[n].first << ' ';
        cout << ans[n].second << '\n';
    }
    return 0;
}
