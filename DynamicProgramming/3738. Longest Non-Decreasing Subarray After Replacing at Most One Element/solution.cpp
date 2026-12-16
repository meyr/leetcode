/*
 *      看到replace at most one element就想到了backward forward來拼接
 *
 *      time  : O(N)
 *      space : O(N)
 */

class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int sz = nums.size(), ans{2};   // 最小的長度就是2 因為可以改變一個所以至少可以2
        if(sz <= 2) return sz;          // 長度2以下答案就是sz

        vector<int> bwd(sz, 1);         // 建立從i往前看最長的 non-decreasing subarray
        for(int i = 1; i < sz; ++i) {
            bwd[i] = nums[i] >= nums[i - 1] ? bwd[i - 1] + 1 : 1;
            ans = max(ans, bwd[i] + (i + 1 < sz ? 1 : 0));
        }

        vector<int> fwd(sz, 1);         // 建立從i往後看最長的 non-decreasing subarray
        for(int i = sz - 2; i >= 0; --i) {
            fwd[i] = nums[i] <= nums[i + 1] ? fwd[i + 1] + 1 : 1;
            ans = max(ans, fwd[i] + (i - 1 >= 0 ? 1 : 0));
        }

        for(int i = 1; i < sz - 1; ++i) {
            if(nums[i - 1] <= nums[i + 1])  // __important__ 必須nums[i - 1] >= nums[i + 1]才接得起來
                ans = max(ans, bwd[i - 1] + fwd[i + 1] + 1);
        }

        return ans;
    }
};
