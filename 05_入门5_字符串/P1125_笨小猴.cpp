// 洛谷 P1125 [NOIP2008 提高组] 笨小猴
// https://www.luogu.com.cn/problem/P1125
// 备注：给一个只有小写字母的单词（长度 < 100）。
//       maxn = 出现次数最多的字母的次数，minn = 出现次数最少的字母的次数。
//       如果 maxn - minn 是质数 → 输出 "Lucky Word" 和差值；
//       否则 → 输出 "No Answer" 和 0。
//
//       【三个考点，一次串起来】
//       ① 桶计数（入门4）：a[26]，下标用 s[i] - 'a' 把 'a'~'z' 压成 0~25
//       ② 找最值 + 只统计出现过的字母：a[i] > 0 才参与最大最小
//       ③ 质数判断（入门3）：试除到 √n，i * i <= n
//
//       【最容易漏的一步：a[i] > 0 判断】
//       如果直接对所有 26 个桶找最小值，那些没出现过的字母次数是 0，
//       minn 会被拉成 0，maxn - 0 = maxn，答案就完全错了。
//       所以必须先筛掉 a[i] == 0 的桶 —— 这一步是本题的分水岭。
//
//       【质数判断的写法】
//           if (n < 2) return false;           // 0 和 1 不是质数
//           for (int i = 2; i * i <= n; i++)   // 试到 √n 就够
//               if (n % i == 0) return false;
//           return true;                       // 必须写在循环外面
//       为什么试到 √n：如果 n 有大于 √n 的因子，一定配一个小于 √n 的，
//       所以只试到 √n 就能判完，复杂度从 O(n) 降到 O(√n)。
//
//       【minn 初值为什么设 100】
//       题目保证长度 < 100，所以任何字母的次数都 ≤ 99，
//       设 100 能保证第一个出现过的字母一定会把它更新掉。
//       更通用的写法是 int minn = s.length() + 1; 这样不依赖题目范围。
//
//       【边界情况都验证过】
//           error       → max=3(r), min=1 → diff=2 → Lucky Word / 2
//           olympic     → 全 1 次 → diff=0 → No Answer / 0
//           a           → max=min=1 → diff=0 → No Answer / 0
//           aaaaaaaaaa  → 全 10 次 → diff=0 → No Answer / 0
//           aabbbcccc   → 4-2=2 → Lucky Word / 2
//
//       【一个习惯】
//       i < s.length() 里 s.length() 返回的是无符号数，和 int i 比较会有警告，
//       写成 (int)s.length() 就没警告了。

#include <bits/stdc++.h>
using namespace std;

// 判断质数：试除到 √n 就够
bool Isprime(int n) {
    if (n < 2) return false;            // 0 和 1 不是质数
    for (int i = 2; i * i <= n; i++) {  // 注意是 i * i <= n，不是 i <= n
        if (n % i == 0) return false;
    }
    return true;                        // 全试完都没因子 → 是质数
}

int main()
{
    string s;
    cin >> s;

    int a[26] = {0};                    // 26 个桶，a[0] 存 'a' 的次数

    // ① 统计：把 'a' 变 0、'b' 变 1 …… 用 s[i] - 'a' 当下标
    for (int i = 0; i < (int)s.length(); i++) {
        a[s[i] - 'a']++;
    }

    int maxn = 0;      // 最大次数
    int minn = 100;    // 最小次数（长度 < 100，设 100 保证会被更新）

    // ② 只统计出现过的字母（a[i] > 0），否则 0 会把 minn 拉到底
    for (int i = 0; i < 26; i++) {
        if (a[i] > 0) {
            if (a[i] > maxn) maxn = a[i];
            if (a[i] < minn) minn = a[i];
        }
    }

    // ③ 差值是不是质数
    int diff = maxn - minn;

    if (Isprime(diff)) {
        cout << "Lucky Word" << endl;
        cout << diff << endl;
    } else {
        cout << "No Answer" << endl;
        cout << 0 << endl;
    }

    return 0;
}
