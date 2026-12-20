// 23:02 시작
// 위상정렬인데, 작은 값부터 우선 하면 됨.
// 인접 리스트를 오름차순 정렬하고, dfs 들어가는 순서도 오름차순으로 하면 자동으로 작은 값 우선임.
// 최대 원소 수는 (32000 + 1) * 32000 / 2 정렬은 NlgN 그냥 인접 행렬로 하는게 더 빠를 듯.
// 인접 행렬은 대략 1억 바이트? 100MB.. 일단 해보자.
// 근데 무조건 인접리스트가 맞는데.. 아 최대 10만개구나 ㅋㅋ
#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>

using namespace std;

vector<vector<int>> adj;
vector<bool> is_in_result;
vector<int> parent_cnt;
vector<int> result;


int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m;
    cin >> n >> m;
    adj.resize(n + 1, vector<int>());
    parent_cnt.resize(n + 1, 0);
    is_in_result.resize(n + 1, false);
    priority_queue<int, vector<int>, greater<int>> pq;
    
    for(int i = 0;i < m;i++){
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        parent_cnt[b]++;
    }

    for(int i = 1;i <= n;i++) pq.push(i);

    while(!pq.empty()){
        int parent = pq.top();
        pq.pop();
        if(!is_in_result[parent] && !parent_cnt[parent]){
            is_in_result[parent] = true;
            result.push_back(parent);
            for(int child : adj[parent])
                if(--parent_cnt[child] == 0) pq.push(child);
        }
        
    }
    
    for(int i : result) cout << i << " ";
        
    return 0;
}