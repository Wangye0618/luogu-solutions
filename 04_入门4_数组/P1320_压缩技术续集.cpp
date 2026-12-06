// 洛谷 P1320 压缩技术（续集）
// https://www.luogu.com.cn/problem/P1320
// 备注：这是 P1319 的【反向】：
//         P1319：给压缩序列 → 输出 N×N 矩阵
//         P1320：给 N×N 矩阵 → 输出压缩序列（先 N，再交替的段长）
//       输入是 N 行，每行 N 个 0/1 字符（无空格）。
//
//       【关键 1：压缩是跨行连续的】
//       整个矩阵按"逐行扫描"压成一维序列，所以 cur 和 cnt 必须
//       声明在【外层循环之外】，不能每行开头重置。
//
//       【关键 2：遇到不同字符才输出上一段】
//         c == cur  →  cnt++
//         c != cur  →  输出 cnt，然后 cnt = 1, cur = c
//       最后循环结束后，还要输出最后一段的 cnt。
//
//       【边界：全 0 或全 1】
//       全 0：全程 c == cur('0')，最后输出一次 → "N N*N"
//       全 1：第一次就 c != cur('0') → 先输出 0（0 个 0），再累计 →
//             "N 0 N*N"  —— 符合题目的段长可以为 0
//
//       例：N=3
//           011
//           011
//           011
//       序列 0 1 1 0 1 1 0 1 1 → 1个0, 2个1, 1个0, 2个1, 1个0, 2个1
//       输出：3 1 2 1 2 1 2
//
//       【注】这题和 P1319 都是"问来的"，不是自己独立做出来的。
//       记录在此，如实标记。

#include <bits/stdc++.h>
using namespace std;

int main()
{
    string s;
    cin >> s;
    int n = s.length();
    cout << n << " ";          // 第一项输出 N

    char cur = '0';            // 从 0 开始
    int cnt = 0;               // 当前段的长度

    // 第一行
    for (int j = 0; j < n; j++) {
        char c = s[j];
        if (c == cur) {
            cnt++;
        } else {
            cout << cnt << " ";   // 上一段结束
            cnt = 1;
            cur = c;
        }
    }

    // 第 2 ~ n 行（cnt 和 cur 接着用，不重置）
    for (int i = 1; i < n; i++) {
        cin >> s;
        for (int j = 0; j < n; j++) {
            char c = s[j];
            if (c == cur) {
                cnt++;
            } else {
                cout << cnt << " ";
                cnt = 1;
                cur = c;
            }
        }
    }

    cout << cnt << endl;       // 最后一段还要输出

    return 0;
}
