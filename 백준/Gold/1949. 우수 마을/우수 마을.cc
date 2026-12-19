// 17:06 시작

#include <iostream>
#include <algorithm>
#include <vector>

using namespace std;

#define USU first
#define NOUSU second
#define ROOT 1

vector<int> visited;
vector<pair<int, int>> result;
vector<int> people;
vector<vector<int>> adj;

void tree(int parent){
    if(visited[parent]) return;
    visited[parent] = true;
    for(int child : adj[parent]){
        if(visited[child]) continue;
        tree(child);
        result[parent].NOUSU += max(result[child].USU, result[child].NOUSU);
        result[parent].USU += result[child].NOUSU;
    }
    result[parent].USU += people[parent];
}


int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    cin >> n;
    visited.resize(n + 1, false);
    people.resize(n + 1, 0);
    adj.resize(n + 1, vector<int>());
    result.resize(n + 1, pair<int, int>(0, 0));
    
    for(int i = 1;i <= n;i++){
        int num;
        cin >> num;
        people[i] = num;
    }
    if(n > 1)
        for(int i = 0;i < n;i++){
            int s, e;
            cin >> s >> e;
            adj[s].push_back(e);
            adj[e].push_back(s);
        }
    tree(ROOT);

    cout << max(result[ROOT].USU, result[ROOT].NOUSU);
    
    return 0;
}