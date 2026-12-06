class Solution {
public:
    int minStepsToTarget(vector<vector<int>>& grid, vector<int>& target) {
        int m = grid.size(), n = grid[0].size();
        vector<int> dirs({1, 2, 4, 8});
        vector<int> dx({-1, 0, 1, 0});
        vector<int> dy({0, 1, 0, -1});
        vector<vector<int>> dp(m, vector<int>(n, 1e5+2));
        queue<pair<int, int>> q;
        for (int j = 0; j < n; j++) {
            if ((grid[0][j] & 1) && dp[0][j] != 1) {
                dp[0][j] = 1;
                q.push({0, j});
            }
            if ((grid[m - 1][j] & 4) && dp[m - 1][j] != 1) {
                dp[m - 1][j] = 1;
                q.push({m - 1, j});
            }
        }

        for (int i = 0; i < m; i++) {
            if ((grid[i][0] & 8) && dp[i][0] != 1) {
                dp[i][0] = 1;
                q.push({i, 0});
            }
            if ((grid[i][n - 1] & 2) && dp[i][n - 1] != 1) {
                dp[i][n - 1] = 1;
                q.push({i, n - 1});
            }
        }
        while (!q.empty()) {
            int x = q.front().first, y = q.front().second;
            int curr = grid[x][y];
            q.pop();
            for (int i = 0; i < 4; i++) {
                if (curr & dirs[i]) {
                    int nx = x + dx[i], ny = y + dy[i];
                    if (nx >= 0 && nx < m && ny >= 0 && ny < n &&
                        dp[nx][ny] > dp[x][y] + 1) {
                        dp[nx][ny] = dp[x][y] + 1;
                        q.push({nx, ny});
                    }
                }
            }
        }
        return dp[target[0]][target[1]] == 1e5+2 ? -1 : dp[target[0]][target[1]];
    }
};
