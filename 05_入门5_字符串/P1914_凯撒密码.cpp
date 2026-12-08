// 洛谷 P1914 小书童——凯撒密码
// https://www.luogu.com.cn/problem/P1914
// 备注：给 n（1 ≤ n ≤ 26）和一个全小写字符串（长度 ≤ 50），
//       每个字母向后移 n 位，'z' 的下一位是 'a'（循环），输出结果。
//
//       【核心：字符是数字，移位就是加减】
//           'a' = 97   'z' = 122
//
//       两种写法：
//
//       写法 A（if / else，本题可用）：
//           if (s[i] + n <= 'z') s[i] = s[i] + n;
//           else                 s[i] = s[i] + n - 26;
//       只在 n ≤ 26 时正确 —— 因为最多溢出一圈。
//
//       写法 B（取模，通用）：
//           n %= 26;
//           s[i] = (s[i] - 'a' + n) % 26 + 'a';
//       先把字符换成 0~25 的编号，加 n 后取模，再换回字符。
//       这个写法对任意 n 都正确，且不用分支。以后"循环位移"都用它。
//
//       【一个细节】
//       s.length() 返回 size_t（无符号），和 int i 比较会有 signed/unsigned 警告。
//       写 (int)s.length() 消掉警告。
//
//       例：n=1, s="abc" → "bcd"
//       例：n=1, s="z"   → "a"

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    string s;
    cin >> n;
    cin >> s;

    for (int i = 0; i < (int)s.length(); i++) {
        if (s[i] + n <= 'z') {
            s[i] = s[i] + n;
        } else {
            s[i] = s[i] + n - 26;
        }
        cout << s[i];
    }
    cout << endl;

    return 0;
}
