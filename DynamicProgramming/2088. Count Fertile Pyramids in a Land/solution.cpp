/*
      1
    1 1 1      h = 2, result = 1
  1 1 1 1 1    h = 3, result = 5 = 1 * 4 + 1
1 1 1 1 1 1 1  h = 4, result = 5 * 4 + 1 = 21
               h = 5, result = 21 * 4 + 1 = 85

                上面這個不能使用 因為會數到重複的pyramids
                先計算x-axis連續的1的個數
                然後每個頂點開始往下找1->3->5->7看可以找到最大的pyramids是多少
                以相同頂點得到的pyramids就是h - 1

    1, 1, 1, 1, 0
    1, 1, 1, 1, 1
    1, 1, 1, 1, 1
    0, 1, 0, 0, 1

    1, [2], [3](2), [4], 0      7 pyramidal plots
    1, [2], [3],    [4], 5
    1,  2,   3,      4,  5
    0,  1,   0,      0,  1


    1,  2,   3,   4,  0
    1, [2], [3],  4,  5         6 inverse pyramidal plots
    1, [2], [3], [4], 5
    0, [1],  0,   0,  1
*/
class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        for(int y = 0; y < m; ++y) {
            for(int x = 1; x < n; ++x) {
                if(grid[y][x])
                    grid[y][x] += grid[y][x - 1] > 0 ? grid[y][x - 1] : 0;
            }
        }
        //print(grid);
        int rtn{};
        for(int y = 0; y < m - 1; ++y) {
            for(int x = 1; x < n - 1; ++x) {
                if(grid[y][x] > 0) {
                    int h = 1, ny = y + 1, nx = x + 1, nl = 3;
                    while(ny < m && nx < n && grid[ny][nx] >= nl) {
                        h++;
                        ny++;
                        nx++;
                        nl += 2;
                    }
                    rtn += h - 1;
                }
            }
        }
        for(int y = m - 1; y >= 1; --y) {
            for(int x = 1; x < n - 1; ++x) {
                if(grid[y][x] > 0) {
                    int h = 1, ny = y - 1, nx = x + 1, nl = 3;
                    while(ny >= 0 && nx < n && grid[ny][nx] >= nl) {
                        h++;
                        ny--;
                        nx++;
                        nl += 2;
                    }
                    rtn += h - 1;
                }
            }
        }
        return rtn;
    }
};

