// 洛谷 P1319 压缩技术
// https://www.luogu.com.cn/problem/P1319
// 备注：给定 N，然后一串数字 a1,a2,a3,...
//       a1 表示「连续的 a1 个 0」，a2 表示「连续的 a2 个 1」，
//       a3 表示「连续的 a3 个 0」……交替下去，直到填满 N×N。
//       要求输出这个 N×N 的 0/1 矩阵。
//
//       【关键：输入个数不定，用 while (cin >> cnt) 读到 EOF】
//       题目只给了 N，没说后面有几个数 → 不能用 for 循环固定次数。
//       cin >> cnt 在读到 EOF 时返回 false，while 自然结束。
//       这是处理「不定长输入」的标准写法。
//
//       【三个变量】
//         cur  —— 当前输出 0 还是 1（每段结束用 1-cur 翻转）
//         col  —— 这一行已经输出几个字符（到 N 就换行并清零）
//         cnt  —— 当前这一段有多少个
//
//       【一维序列 → 二维方阵】
//       压缩数据是一维的（一长串 0/1），但输出要 N 个一行。
//       靠 col 计数：col 到达 N 就换行、清零。
//
//       例：N=3，输入 1 2 1 2 1 2
//         1 个 0 → 0
//         2 个 1 → 1 1
//         1 个 0 → 0
//         2 个 1 → 1 1
//         1 个 0 → 0
//         2 个 1 → 1 1
//         序列：0 1 1 0 1 1 0 1 1
//         输出：
//           011
//           011
//           011

#include <bits/stdc++.h>
using namespace std;

int main()
{
    int N;
    cin >> N;

    int cur = 0;      // 当前要输出的数字：0 或 1
    int col = 0;      // 当前行已经输出几个

    int cnt;
    while (cin >> cnt) {              // 读到 EOF 为止
        for (int i = 0; i < cnt; i++) {
            cout << cur;
            col++;
            if (col == N) {           // 这一行满了
                cout << endl;
                col = 0;
            }
        }
        cur = 1 - cur;                // 0 和 1 翻转
    }

    return 0;
}
