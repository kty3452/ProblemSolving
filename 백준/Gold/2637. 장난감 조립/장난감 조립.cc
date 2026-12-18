// 16:04 시작
// 위상정렬인데, 기본부품과 중간부품을 잘 파악해서 나누는게 중요한듯.

#include <iostream>
#include <algorithm>
#include <vector>

using namespace std;

#define F first
#define S second
#define pii pair<int, int>

vector<vector<pii>> adj;
vector<bool> calculated;

void dfs(int base, vector<vector<int>>& result){
    if(calculated[base]) return;
    calculated[base] = true;
    if(adj[base].empty()){
        result[base][base] = 1;
        return;
    }
    for(auto [num, cnt] : adj[base]){
        dfs(num, result);
        for(int i = 1;i < result.size();i++){
            result[base][i] += (result[num][i] * cnt); 
        }
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    
    int n, m;
    cin >> n >> m;

    adj.resize(n + 1, vector<pii>());
    calculated.resize(n + 1, false);
    for(int i = 0;i < m;i++){
        int x, y, k;
        cin >> x >> y >> k;
        adj[x].push_back({y, k});
    }

    vector<vector<int>> result(n + 1, vector<int>(n + 1, 0));
    dfs(n, result);
    for(int i = 1;i <= n;i++){
        if(result[n][i]) cout << i << " " << result[n][i] << "\n";
    }
    
    return 0;
}