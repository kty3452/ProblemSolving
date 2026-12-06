// 14:22 시작
// 올리는 위치, 내리는 위치가 어디로 바뀌냐가 중요한듯. 로봇들이 이동 가능하냐도 중요하고.
// 로봇은 계속 올라올테니 최대 횟수는 1000 * 100 * 2 = 20만. 완전탐색도 충분하겠군.
// 0으로 바뀔 때마다 0으로 바뀐 횟수를 더해주면 될거고.

#include <iostream>
#include <vector>

using namespace std;

int main() {
    int n, k;
    cin >> n >> k;
    int up_place = 0;
    int down_place = n - 1;
    int cnt_zero = 0;
    int floor = 0;
    vector<int> conveir(n * 2, 0);
    vector<bool> robot(n * 2, false);
    
    for(int i = 0;i < n * 2;i++){
        cin >> conveir[i];
    }

    while(cnt_zero < k){
        // 1. 벨트 회전
        up_place = (up_place + (2 * n - 1)) % (2 * n);
        down_place = (down_place + (2 * n - 1)) % (2 * n);
        if(robot[down_place]) robot[down_place] = false;

        // 2. 앞으로 이동(가능하다면)
        int cur = (down_place + (2 * n - 1)) % (2 * n);
        for(int i = 0;i < n - 1;i++){
            int next = (cur + 1) % (2 * n);
            if(robot[cur] == true && robot[next] == false && conveir[next] > 0){
                conveir[next]--;
                robot[cur] = false;
                robot[next] = true;
                if(conveir[next] == 0) cnt_zero++;
            }
            cur = (cur + (2 * n - 1)) % (2 * n);    
            
        }
        if(robot[down_place]) robot[down_place] = false;

        // 3. 컨베이어 위에 올림
        if(conveir[up_place] > 0){
            robot[up_place] = true;
            conveir[up_place]--;
            if(conveir[up_place] == 0) cnt_zero++;
        }

        floor++;
    }

    
    cout << floor;
    
    return 0;
}