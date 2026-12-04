/*
 *      ref : https://leetcode.com/problems/sort-items-by-groups-respecting-dependencies/solutions/402945/c-with-picture-generic-topological-sort-xpuwu/
 *
 *      題目的意思是給你items每個items有個group定義了每個item屬於那個group <-- 直到這邊都還有可以使用union find
 *      但是困難點就是beforeItems, 每個item都有必須排在自己前面的items     <-- 這就像是修這門課必須先修其他課
 *
 *      因為有inter-group關係和extra-group關係, 所以引進virtual node 代表group的開始和結束  __important__
 *      類似union find也可以引用virtual node來代表額外的連結關係
 *      例如:
 *              group = [3, 4, 6], 其中8和10就是virtual node來代表group的起點和終點, 這樣就可以表示group的關係
 *
 *                 8
 *               / | \
 *              /  |  \
 *             /   |   \
 *            3    4    6
 *            \    |    /
 *             \   |   /
 *              \  |  /
 *                10
 *
 *      beforeItem就是把兩個node連接再一起  例如: beforemItems=[[], [6]] 就是把node 6連接到 node 1
 *      因為node 6必須先完成才可以換到node 1
 *
 *                      6 ----> 1   所以beforeItem讓graph變成有向圖
 *
 *      所有的beforeItem都修過了才可以選修自己 --> topologic sort
 *      至於沒group的node, 應該可以隨便排列, 參考的ref因為沒使用topologic sort改用dfs來找, 所以使用for依序排列
 */
class Solution {
public:
    // 0 : not handled, 1 : handling, 2 : handled
    bool topSort(vector<unordered_set<int>>& al, int i, vector<int>& res, vector<int>& stat) {
        if (stat[i] != 0) return stat[i] == 2;
        stat[i] = 1;
        for (auto n : al[i])
            if (!topSort(al, n, res, stat)) return false;
        stat[i] = 2;
        res.push_back(i);
        return true;
    }
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        vector<int> res_tmp, res(n), stat(n + 2 * m); // n + group[i] : start group
        vector<unordered_set<int>> al(n + 2 * m); // graph
        for (auto i = 0; i < n; ++i) {
            if (group[i] != -1) {
                al[n + group[i]].insert(i); // n + group[i] -> i
                al[i].insert(n + m + group[i]);// i -> n + m + group[i]
            }
            for (auto j : beforeItems[i]) {
                if (group[i] != -1 && group[i] == group[j]) al[j].insert(i); // same group
                else { // not the same group
                    auto ig = group[i] == -1 ? i : n + group[i];
                    auto jg = group[j] == -1 ? j : n + m + group[j];
                    al[jg].insert(ig);
                }
            }
        }
        for (int n = al.size() - 1; n >= 0; --n) // 從最後開始bottom, nodes, top
            if (!topSort(al, n, res_tmp, stat)) return {};
        reverse(begin(res_tmp), end(res_tmp));
        copy_if(begin(res_tmp), end(res_tmp), res.begin(), [&](int i) {return i < n; });
        return res;
    }
};
/*
 *      如果要完全使用topologic sort必須使用兩個, 一個是group內, 一個是group之間的topologic sort
 *      參考官方soution
 *
 */
class Solution {
public:
    vector<int> topSort(vector<int>& deg, vector<vector<int>>& graph, vector<int>& items) {
        queue<int> Q;
        for (auto& item: items) {
            if (deg[item] == 0) {
                Q.push(item);
            }
        }
        vector<int> res;
        while (!Q.empty()) {
            int u = Q.front();
            Q.pop();
            res.emplace_back(u);
            for (auto& v: graph[u]) {
                if (--deg[v] == 0) {
                    Q.push(v);
                }
            }
        }
        return res.size() == items.size() ? res : vector<int>{};
    }

    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        vector<vector<int>> groupItem(n + m);

        // 组间和组内依赖图
        vector<vector<int>> groupGraph(n + m);
        vector<vector<int>> itemGraph(n);

        // 组间和组内入度数组
        vector<int> groupDegree(n + m, 0);
        vector<int> itemDegree(n, 0);

        vector<int> id;
        for (int i = 0; i < n + m; ++i) {
            id.emplace_back(i);
        }

        int leftId = m;
        // 给未分配的 item 分配一个 groupId
        for (int i = 0; i < n; ++i) {
            if (group[i] == -1) {
                group[i] = leftId;
                leftId += 1;
            }
            groupItem[group[i]].emplace_back(i);
        }
        // 依赖关系建图
        for (int i = 0; i < n; ++i) {
            int curGroupId = group[i];
            for (auto& item: beforeItems[i]) {
                int beforeGroupId = group[item];
                if (beforeGroupId == curGroupId) {
                    itemDegree[i] += 1;
                    itemGraph[item].emplace_back(i);
                } else {
                    groupDegree[curGroupId] += 1;
                    groupGraph[beforeGroupId].emplace_back(curGroupId);
                }
            }
        }

        // 组间拓扑关系排序
        vector<int> groupTopSort = topSort(groupDegree, groupGraph, id);
        if (groupTopSort.size() == 0) {
            return vector<int>{};
        }
        vector<int> ans;
        // 组内拓扑关系排序
        for (auto& curGroupId: groupTopSort) {
            int size = groupItem[curGroupId].size();
            if (size == 0) {
                continue;
            }
            vector<int> res = topSort(itemDegree, itemGraph, groupItem[curGroupId]);
            if (res.size() == 0) {
                return vector<int>{};
            }
            for (auto& item: res) {
                ans.emplace_back(item);
            }
        }
        return ans;
    }
};
