#include <iostream>
#include <climits>
#include <algorithm>

using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    
    int n;
    cin >> n;
    int dp[1000001];
    fill(dp + 1, dp + n + 1, INT_MAX);
    dp[n] = 0;
    
    for(int i = n;i > 1;i--){
        if(dp[i] != INT_MAX){
            if(i % 2 == 0) dp[i / 2] = min(dp[i / 2], dp[i] + 1);
            if(i % 3 == 0) dp[i / 3] = min(dp[i / 3], dp[i] + 1);
            dp[i - 1] = min(dp[i - 1], dp[i] + 1);
        }
    }
    
    cout << dp[1];
    
    return 0;
}