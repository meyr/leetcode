/*
 *     count : 1, 2, 3, 4, 5
 *     rank  : 1, 2, 3, [4], 5
 *                   <   >=
 *
 *      time  : O(logM), M : INT_MAX
 *      space : O(1)
 */
class Solution {
    using ll = long long;
    ll lcm(const ll& a, const ll& b) {
        return (long long)a * b / gcd(a, b);
    }

    ll count(const ll& mid, const ll& a, const ll& b, const ll& c) {
        return mid / a + mid / b + mid / c
              - mid/lcm(a, b) - mid/lcm(b, c) - mid/lcm(c, a)
              + mid/lcm(a, lcm(b, c));
    }
public:
    int nthUglyNumber(int n, int a, int b, int c) {
        ll left = 1, right = INT_MAX;
        while(left < right) {
            ll mid = left + (right - left) / 2;
            if(count(mid, a, b, c) < n) left = mid + 1;
            else right = mid;
        }
        return left;
    }
};
