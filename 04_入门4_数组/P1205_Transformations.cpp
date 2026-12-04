// 洛谷 P1205 [USACO1.2] 方块转换 Transformations
// https://www.luogu.com.cn/problem/P1205
// 备注：给两个 n×n 的黑白图案 a 和 b（n ≤ 10），判断 a 经过哪种变换能得到 b。
//       输出 1~7：
//         1 顺时针 90°    2 顺时针 180°   3 顺时针 270°   4 左右镜像
//         5 镜像 + 旋转   6 完全不变      7 以上都不是
//
//       【四种坐标映射（核心，容易记错）】
//         b[i][j] = a[n-1-j][i]        顺时针 90°
//         b[i][j] = a[n-1-i][n-1-j]    顺时针 180°
//         b[i][j] = a[j][n-1-i]        顺时针 270°
//         b[i][j] = a[i][n-1-j]        左右镜像
//
//       记忆方法：用 3×3 走一遍
//         1 2 3        顺时针 90°   →   7 4 1
//         4 5 6                        8 5 2
//         7 8 9                        9 6 3
//         b[0][0] = 7 = a[2][0] = a[n-1-0][0]  ✓
//
//       【bool 函数的结构 —— 这里最容易漏】
//         return false 在【循环里面】：发现一个不匹配就立刻判否
//         return true  在【循环外面】：全部检查完才下结论
//       缺了最后那个 return true，函数返回未定义值 —— 有时候对有时候错。
//       这和 P5723 的 isPrime 是同一个骨架。
//
//       【变换 5 的写法：改 a → 复用 check → 恢复】
//         先 reverse 每一行（左右镜像），再复用 check90/180/270，
//         比另写 3 个函数干净。记得最后把 a 恢复（saved 备份）。
//
//       7 个判断按顺序 return 0，避免嵌套 else if —— 结构更清楚。

#include <bits/stdc++.h>
using namespace std;

int n;
string a[15], b[15];

bool check90() {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (a[n - 1 - j][i] != b[i][j]) return false;
    return true;
}

bool check180() {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (a[n - 1 - i][n - 1 - j] != b[i][j]) return false;
    return true;
}

bool check270() {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (a[j][n - 1 - i] != b[i][j]) return false;
    return true;
}

bool checkReflect() {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (a[i][n - 1 - j] != b[i][j]) return false;
    return true;
}

int main()
{
    cin >> n;
    for (int i = 0; i < n; i++) cin >> a[i];
    for (int i = 0; i < n; i++) cin >> b[i];

    if (check90())      { cout << 1 << endl; return 0; }
    if (check180())     { cout << 2 << endl; return 0; }
    if (check270())     { cout << 3 << endl; return 0; }
    if (checkReflect()) { cout << 4 << endl; return 0; }

    // 变换 5：先把 a 左右镜像，再试 90/180/270
    string saved[15];
    for (int i = 0; i < n; i++) saved[i] = a[i];
    for (int i = 0; i < n; i++) reverse(a[i].begin(), a[i].end());

    if (check90() || check180() || check270()) { cout << 5 << endl; return 0; }

    // 恢复原样（后面还要用原始 a 判断变换 6）
    for (int i = 0; i < n; i++) a[i] = saved[i];

    // 变换 6：完全相同
    bool same = true;
    for (int i = 0; i < n; i++)
        if (a[i] != b[i]) same = false;
    if (same) { cout << 6 << endl; return 0; }

    cout << 7 << endl;
    return 0;
}
