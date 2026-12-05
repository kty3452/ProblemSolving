// 18:36 시작
// 진실을 말하냐 안말하냐 두 가지의 수, 2^50..은 너무 많은데
// 최대한 구라를 치는게 나으니까.. 음.. 구라를 치면 안될때만 구라치기?
// 순서는 의미가 없고.. 듣느냐 마느냐가 중요하지.
// 진실을 아는 사람과 오는 사람으로 연결되어 있으면 그 사람들도 진실을 안다고 판정해야 맞는거지.

#include <iostream>
#include <vector>
#include <queue>

using namespace std;

int main() {
    int n, m;
    cin >> n >> m;

    vector<bool> know_true(n + 1, 0);
    queue<int> q;
    int true_cnt;
    cin >> true_cnt;
    while(true_cnt--){
        int person;
        cin >> person;
        know_true[person] = true;
        q.push(person);
    }

    vector<vector<bool>> adm(n + 1, vector<bool>(n + 1, false));
    vector<vector<int>> come_list(m, vector<int>());
    for(int i = 0;i < m;i++){
        int come_cnt;
        cin >> come_cnt;
        vector<int> people;
        while(come_cnt--){
            int person;
            cin >> person;
            come_list[i].push_back(person);
            people.push_back(person);
        }
        for(int i = 0;i < people.size();i++){
            for(int j = i + 1;j < people.size();j++){
                adm[people[i]][people[j]] = true;
                adm[people[j]][people[i]] = true;
            }
        }
    }

    while(!q.empty()){
        int person = q.front();
        q.pop();
        for(int i = 1;i <= n;i++){
            if(know_true[person] && adm[person][i] && !know_true[i]){
                know_true[i] = true;
                q.push(i);
            }
        }
    }
    int total = m;
    for(int i = 0;i < come_list.size();i++){
        for(int j = 0;j < come_list[i].size();j++){
            if(know_true[come_list[i][j]]){
                total--;
                break;
            }
        }
    }
    
    cout << total;
    
    return 0;
}