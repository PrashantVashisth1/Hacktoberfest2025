class Solution {
public:

    int n,m;
    vector<vector<int>>a;
    int dp[1005][1005];

    int rec(int i, int j) {
        // pruning
        if(i>=n && j>=m) {
            return 0;
        }
        // base-case
        if(i==n-1 && j==m-1) {
            return 0;
        }
        // cache-check
        if(dp[i][j]!=-1) {
            return dp[i][j];
        }
        // compute
        int ans = 0;
        if(((i>0 && j+1<=m-1) && a[i-1][j+1]>a[i][j])) {
            ans = 1 + rec(i-1, j+1);
        }
        if((i>=0 && j+1<=m-1) && a[i][j+1]>a[i][j]) {
            ans = max(ans, 1 + rec(i, j+1));
        }
        if((i+1<=n-1 && j+1<=m-1) && a[i+1][j+1]>a[i][j]) {
            ans = max(ans, 1 + rec(i+1, j+1));
        }
        // save & return
        return dp[i][j] = ans;
    }

    int maxMoves(vector<vector<int>>& grid) {
        n=grid.size();
        m = grid[0].size();
        a.resize(n, vector<int>(m));
        a=grid;
        memset(dp, -1, sizeof(dp));
        int ans = 0;
        for(int i=0; i<n; i++) {
            ans=max(ans, rec(i,0));
        }
        return ans;
    }
};
