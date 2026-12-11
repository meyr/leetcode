/*
 *      參考hint
 *
 *      看到at most one index可以被取代就想到了是forward 和 backward問題
 *      因為只有這個才可以判斷 改變一個index就可以變成subsequence
 *
 */
class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int szs = s.size(), szt = t.size();
        if(szs == 1) return true;               // s只有一個 那一定可以改變成 t的subsequence
        if(szs > szt) return false;             // sizeof(s) > sizeof(t) 那一定不可能是 t的subsequence

        // backward
        vector<int> bwd(szs, szt);
        for(int i = 0, j = 0; i < szs && j < szt; ++j) {
            if(s[i] == t[j]) {
                bwd[i] = j;
                ++i;
            }
        }

        if(bwd.back() < szt) return true;       // 全部的s都在t內 不需要改變一個index
        if(bwd[szs - 2] < szt - 1) return true; // 前面N-1個都在t內 最後一個index一定可以變成t的char

        // forward
        vector<int> fwd(szs, -1);
        for(int i = szs - 1, j = szt - 1; i >= 0 && j >= 0; --j) {
            if(s[i] == t[j]) {
                fwd[i] = j;
                --i;
            }
        }
        if(fwd[1] > 0) return true;             // 後 N-1個都在t內 第一個index一定可以變成t的char

        // change one char
        for(int i = 1; i < szs - 1; ++i) {
            if(bwd[i - 1] < szt && fwd[i + 1] > -1 && bwd[i - 1] + 1 < fwd[i + 1]) {        // __important__ bwd[i - 1] + 1 < fwd[i + 1] 因為要留一個char讓s[i] = t[j]
                return true;
            }
        }

        return false;
    }
};
