// 洛谷 P1957 口算练习题
// https://www.luogu.com.cn/problem/P1957
// 备注：第一行给 i，接着 i 行。每行要么三个数据（a/b/c + 两个运算数），
//       要么两个数据（省掉运算类型，沿用上一行的）。
//       a=加 b=减 c=乘。
//       输出 2*i 行：先输出完整算式（如 5+8=13），再输出算式的总长度（6）。
//
//       【核心：last_op 要跨行保持】
//       每行不一定有运算类型，所以要把上一次的类型存起来，
//       遇到两个数据时不动它 —— 这就是「状态要在循环外面」。
//
//       【两个字符串工具函数】
//       stoi(s)      ：string → int。因为第一个数据可能是 "a" 也可能是 "5"，
//                      我们先当字符串读，是字母就走分支，是数字就用 stoi 转回来。
//       to_string(x) ：int → string。拼接算式要用字符串，数字得先转。
//
//       【单引号 vs 双引号（这题两者都用到了）】
//         char last_op      → 字符，和 'a' 'b' 'c' 用【单引号】比较
//         string op_str     → 字符串，赋值用【双引号】"+" "-" "*"
//       规则：看左边类型。char 配单引号，string 配双引号。
//       写成 string s = 'a'; 编译直接报 invalid conversion from 'char' to 'const char*'。
//       写成 if (last_op == "a") 会报 ISO C++ forbids comparison between pointer and integer。
//
//       【踩过的坑：'32' 不是 32】
//       int x = '32';  能编译，但值是 13106（'3'*256 + '2'）。
//       单引号里只能有 1 个字符，多字符常量的值是实现定义的。
//       想要数字 32 就写 32，不加引号。
//
//       【一个可以更简洁的写法（本题没用，但值得知道）】
//       op_str 用 char 就够，因为符号就一个字：
//         char op;
//         switch (last_op) {
//           case 'a': res = a + b; op = '+'; break;
//           case 'b': res = a - b; op = '-'; break;
//           default : res = a * b; op = '*'; break;
//         }
//         string eq = to_string(a) + op + to_string(b) + "=" + to_string(res);
//       string + char 是合法的（operator+ 有接受 char 的重载），
//       而且一条 switch 代替两条 if 链，少一个变量。
//
//       样例：
//           4
//           a 5 8      →  5+8=13       长度 6
//           2 3        →  2+3=5        长度 5   （沿用 a）
//           b 10 4     →  10-4=6       长度 6
//           c 6 7      →  6*7=42       长度 6

#include <bits/stdc++.h>
using namespace std;

int main()
{
    int n;
    cin >> n;

    // 题目保证第一行含运算类型；这里的初值只为避免「未初始化变量」
    char last_op = 'a';

    for (int i = 0; i < n; i++) {
        string s;
        cin >> s;                 // 先当字符串读：可能是 "a"，也可能是 "5"

        int a, b, res;

        if (s[0] == 'a' || s[0] == 'b' || s[0] == 'c') {
            last_op = s[0];       // 三个数据：更新运算类型
            cin >> a >> b;
        } else {
            a = stoi(s);          // 两个数据：string → int，类型沿用上一次
            cin >> b;
        }

        // 按运算类型算结果
        if (last_op == 'a')      res = a + b;
        else if (last_op == 'b') res = a - b;
        else                     res = a * b;

        // 运算类型 → 符号（char 换成 string，方便拼算式）
        string op_str = "";
        if (last_op == 'a') op_str = "+";
        if (last_op == 'b') op_str = "-";
        if (last_op == 'c') op_str = "*";

        // 拼成 "5+8=13" 这种
        string equation = to_string(a) + op_str + to_string(b) + "=" + to_string(res);

        cout << equation << endl;
        cout << equation.length() << endl;    // 算式的总长度（字符个数）
    }

    return 0;
}
