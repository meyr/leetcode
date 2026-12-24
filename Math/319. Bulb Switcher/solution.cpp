/*
 *      數學題還真是苦手
 *      參考:https://leetcode.com/problems/bulb-switcher/solutions/3234982/bulb-switcher-by-leetcode-vk06/
 *
 *      給你一個數字n 代表了有n個店電燈 預設所有的電燈都是off
 *      有n個電燈就跑n個round, 每個round i 就是把i個倍數電燈toggle 例如 i = 2, 則2, 4, 6, 8, 10, ...的電燈toggle
 *
 *
 *      n = 8
 *                  1  2  3  4  5  6  7  8
 *      round 0 :   x  x  x  x  x  x  x  x
 *      round 1 :   o  o  o  o  o  o  o  o    因為1是每個數的因數 所以全部toggle
 *      round 2 :   o  x  o  x  o  x  o  x
 *      round 3 :   o  x  x  x  o  o  o  x
 *      round 4 :   o  x  x  o  o  o  o  o
 *      round 5 :   o  x  x  o  x  o  o  o
 *      round 6 :   o  x  x  o  x  x  o  o
 *      round 7 :   o  x  x  o  x  x  x  o
 *      round 8 :   o  x  x  o  x  x  x  x    所以答案是2
 *
 *
 *      每一個數會on還是off是根據它可以被那些數分解
 *      ex: 12 = 1x12, 2x6, 3x4 --> 因為有六次所以是 off
 *           9 = 1x9,  3x3      --> 因為只有五次所以是on
 *
 *      數字9剛好是pow(3, 2) 也就是3的平方 所以只會有奇數次 一定是on
 *      根據這個特行可以寫出以下的code
 *
 *      int ans{};
 *      for(int i = 1; i <= n; ++i) {
 *          if(sqrt(i) * sqrt(i) == i)
 *              ans++;
 *      }
 *
 *      或是
 *      int ans{};
 *      int i{1};
 *      while(i * i <= n) {
 *          ans++;
 *          i++;
 *      }
 *
 *      其實就是找出小於等於n以下的pow(i, 2)的數字, 1, 4, 9, 16, 25, ....
 *      如果我們對n進行 sqrt(n) 就是找出最小的pow(i, 2)數字
 *      例如: sqrt(8) = 2.xx  <-- 也就是2是最大的pow(i, 2)數字 這也表示了只有兩個數字可以被分解成pow(i, 2)
 *      所以答案是2
 */
class Solution {
public:
    int bulbSwitch(int n) {
        return sqrt(n);
    }
};

