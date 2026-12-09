/*
 *      因為1 <= sub.length <= s.length <= 5000 所以直接使用暴力破解
 *      每個len = sub.size() 的substring都進行比較
 *
 *      time  : O(P + NM)  N : size of s, M : size of sub
 *      space : O(P)   P : sizo of mappings
 */
class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        unordered_map<char, unordered_set<char>> ump;
        for(auto& m : mappings)
            ump[m[0]].insert(m[1]);
        int sz = sub.size();
        for(int i = 0; i <= s.size() - sz; ++i) {
            bool found{true};
            for(int j = i, k = 0; j < i + sz; ++j, ++k) {
                if(s[j] != sub[k]) {
                    if(!ump.count(sub[k]) || !ump[sub[k]].count(s[j])) {
                        found = false;
                        break;
                    }
                }
            }
            if(found)
                return true;
        }
        return false;
    }
};
