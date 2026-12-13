# cyanLib

这是一个收录了算法竞赛常用功能的库

## 目录

- [功能](#功能)

- [怎么用](#怎么用)

- [具体用法](#具体用法)

  - [报错](#报错)

  - [高精度](#高精度)

  - [ 双端队列及扩展](# 双端队列及扩展)

  - [c_vector](#c_vector)

  - [dsu](#dsu)

- [报错消息](#报错消息)

- [这些文件是干什么的？](#这些文件是干什么的)

- [速度](#速度)

- [程序退出码](#程序退出码)

## 功能

具体用法看具体章节！

| 接口                                                                | 作用                                                |
|:------------------------------------------------------------------- | --------------------------------------------------- |
| `hp_add(a, b)` / `hp_sub(a, b)` / `hp_mul(a, b)`/ `hp_div_hh(a, b)` | 高精度运算，a和b都是string                          |
| `hp_div(a, b)`                                                      | 高精除低精，更快，b是int                            |
| `cyan_que<T>`                                                       | 队列                                                |
| `cyan_stc<T>`                                                       | 栈                                                  |
| `cyan_dqe<T>`                                                       | 双端队列                                            |
| `c_vector<T>`                                                       | 不用给大小的数组，下标越界自动翻倍                  |
| `dsu<T>`                                                            | 并查集                                              |
| `Tree<T>`                                                           | 有根树                                              |
| `io`                                                                | 快读快写对象，当 `cin`/`cout` 用（同时当cin和cout） |

## 怎么用

`HEAD.hpp`、`ansiopen.hpp`、`FastIO.hpp`、`libmain.hpp`、`Tree.hpp` 放同一目录，然后：

```cpp
#include"libmain.hpp"
```

```
g++ -std=c++23 -O2 main.cpp -o main
```

`#include<bits/stdc++.h>`、`using namespace std` 都是现成的，不用再写。C++17 以下编译不过。**所有头文件都只在一个 `.cpp` 里 include 一次**，它们没有包含保护。

嫌麻烦可以双击install.bat，直接用尖括号

$\color{red}{\textbf{\textsf{注意：}}}$ devc++使用内置的硬编码的目录，不在环境变量里所有install.bat双击无效，需要手动放进目录（并且5.11附带的编译器不能用c++17）

## 具体用法

这里收录了每个功能具体的用法

#### 报错

底层报错调用`pte`函数，因为无法在编译器检查，所以报错方法是**在终端输出一行红字，不处理输入**

如果你希望在报错时直接退出程序，在文件开始时加入这个即可

```cpp
#define IF_PRINT_ERROR_EXIT 1
#include "libmain.hpp"
//你的代码
```

如果你希望更加个性化一点，可以自己定义报错颜色！

```cpp
#define ANSI_COLOR /*必须是6位16进制*/00ff00//纯绿色
#include "libmain.hpp"
//你的代码
```

$\textcolor{#451155}{\text{把}}\textcolor{#73d965}{\text{A}}\textcolor{#60f0e8}{\text{N}}\textcolor{#5fc64f}{\text{S}}\textcolor{#797e0b}{\text{I}}\textcolor{#d2a424}{\text{\_}}\textcolor{#e662d4}{\text{C}}\textcolor{#b529e3}{\text{O}}\textcolor{#39b62e}{\text{L}}\textcolor{#4d39b7}{\text{O}}\textcolor{#a3a291}{\text{R}}\textcolor{#540277}{\text{设}}\textcolor{#7c0cb2}{\text{为}}\textcolor{#2ac813}{\text{6}}\textcolor{#cc49cb}{\text{7}}\textcolor{#0ec7fc}{\text{6}}\textcolor{#8ae23c}{\text{7}}\textcolor{#2493a0}{\text{6}}\textcolor{#abaf1c}{\text{7}}\textcolor{#0d4242}{\text{可}}\textcolor{#86888f}{\text{以}}\textcolor{#0ce0bb}{\text{获}}\textcolor{#7b8033}{\text{得}}\textcolor{#937e22}{\text{高}}\textcolor{#30eb3f}{\text{端}}\textcolor{#c067ff}{\text{大}}\textcolor{#3f8575}{\text{气}}\textcolor{#335ce7}{\text{上}}\textcolor{#0170ae}{\text{档}}\textcolor{#5d8f7b}{\text{次}}\textcolor{#3329ef}{\text{的}}\textcolor{#9e9608}{\text{随}}\textcolor{#ffcdc1}{\text{机}}\textcolor{#562e67}{\text{彩}}\textcolor{#87612d}{\text{色}}\textcolor{#8f31d0}{\text{闪}}\textcolor{#a168ad}{\text{烁}}\textcolor{#b5d4b0}{\text{报}}\textcolor{#58c055}{\text{错}}\textcolor{#6aa226}{\text{！}}$

#### 高精度

数字必须是规范写法（不得有前导零，不得有正号，不得单独负号/多个负号/-0，不得有非数字/负号字符，不得为空串，不得除以0），否则报错`cyanlib:Invalid input.(in function"...")`

函数返回的字符串同样符合规范

- **除法向零取整**，余数丢掉：$100 \div 8$ 得 $12$ ，$-7 \div 2$ 得 $-3$。

#### 双端队列及扩展

三个类都是 `template<class T>`（能出里各种类型），元素类型只要**能默认构造**就行（`int`、`long long`、`pair`、`string`、普通 `struct`）。

构造时传“最多同时装几个”，省扩容时间

| 操作                | `cyan_que`            | `cyan_stc`            | `cyan_dqe`            |
| ------------------- | --------------------- | --------------------- | --------------------- |
| 队尾加入            | `push(x)`             | `push(x)`             | `pu_b(x)`             |
| 队头加入            | 报错                  | 报错                  | `pu_f(x)`             |
| 弹队头              | `pop()`               | 报错                  | `po_f()`              |
| 弹队尾              | 报错                  | `pop()`               | `po_b()`              |
| 读队头              | `front()`             | 报错                  | `g_f()`               |
| 读队尾              | `g_b()`               | `top()`               | `g_b()`               |
| 第 i 个（从队头数） | `[i]`                 | `[i]`                 | `[i]`                 |
| 元素个数            | `size()`              | `size()`              | `size()`              |
| 判空 / 清空         | `empty()` / `clear()` | `empty()` / `clear()` | `empty()` / `clear()` |

库的名称->std对应功能`push`→`push`，`front`/`top`→`front`/`top`，`pop`→`pop`，`pu_f`/`pu_b`→`push_front`/`push_back`，`po_f`/`po_b`→`pop_front`/`pop_back`，`g_f`/`g_b`→`front`/`back`

- `front()`、`top()`、`g_f()`、`g_b()`、`[]` 返回的都是引用，能直接改：`q.front() += 1;`

- 报错的操作会报错，什么都不做，数据不会被改坏。

- **空容器上 `pop`、读队头队尾**，**下标越界或负数**，**构造时传负的容量**，都只报错，不崩、数据也不变。

- `clear()` 保留容量，多组数据可以反复用。

- 内存约 `(容量 + 16) × sizeof(T)`，`cyan_que<int>` 传 100 万大约 4 MB。

#### c_vector

不用给大小，声明完直接当下标用，越界自动翻倍扩容：

```cpp
c_vector<int> x;

x[0] = 10;

x[5] = 60;      //自动扩容，中间的 x[1]~x[4] 是 0
```

- 没赋过值的格子是默认值（`int` 就是 0），拿来当桶、计数最省事，不用先算最大值。

- `size()` 是当前开出来的格子数，不是“用过几个下标”。

- 下标不能是负数；`clear()` 清空。

- 元素类型同样要能默认构造。

#### dsu

并查集，值直接丢进去，不用先离散化成编号

| 方法        | 说明                                                                       |
| ----------- | -------------------------------------------------------------------------- |
| merge(x, y) | 合并两个集合，成功返回 `true`，本来就在一起返回 `false`                    |
| same(x, y)  | 是否同一集合；任一方没出现过返回 `false`（**不会新建**）                   |
| find(x)     | 返回 `x` 所在集合的根节点；`x` 没出现过会新建一个只含它的集合（返回x本身） |

路径压缩 + 按秩合并，平均接近 O(1)。

- `T` 要能用 `map` 比较、能默认构造。

- 内存约 `(元素个数 + 16) × 8 字节`，另加一个 `map`。

#### Tree

有根树，节点值直接丢进去，内部自动转成编号，所有可以默认构造的类型都行。边只能父→子。

```cpp
Tree<int> t;
for (int i = 1; i <= n; i++)t.push(i);
for (int i = 2; i <= n; i++)t.pushedge(fa[i], i);   //fa[i] 是 i 的父亲
t.build(1);                                          //以 1 为根预处理

cout << t.depth(x) << " " << t.subsize(x) << "\n";
for (int x : t.preorder())cout << x << " ";
```

| 方法             | 说明                                                                                                   |
| ---------------- | ------------------------------------------------------------------------------------------------------ |
| `push(x)`        | 注册一个节点                                                                                           |
| `pushedge(a, b)` | 连一条 `a -> b` 的边，`a` 是父亲，`b` 是儿子                                                           |
| `getson(x)`      | 返回 `x` 的儿子（返回的是值）                                                                          |
| `build(root)`    | 以 `root` 为根预处理，O(n)，之后 `father/depth/subsize/height/leafcount/dfn/preorder/postorder` 才能用 |
| `father(x)`      | 父亲；根返回根自己                                                                                     |
| `depth(x)`       | 深度，根是 0                                                                                           |
| `subsize(x)`     | 子树大小                                                                                               |
| `height()`       | 树高（边数），单点树是 0                                                                               |
| `leafcount()`    | 叶子数                                                                                                 |
| `dfn(x)`         | 先序编号，0 到 n-1；子树区间是 `[dfn(x), dfn(x)+subsize(x)-1]`                                         |
| `preorder()`     | 先序序列（返回的是值）                                                                                 |
| `postorder()`    | 后序序列（返回的是值）                                                                                 |
| `clear()`        | 清空，多组数据可以反复用                                                                               |
| `size()`         | 节点数                                                                                                 |
| `empty()`        | 判空                                                                                                   |
| `has(x)`         | 有没有注册过这个值                                                                                     |

- 节点必须先用 `push` 过，`pushedge` 和 `getson` 遇到没注册的值会报错。
- 同一个值 `push` 两次会覆盖编号，之前连在这个节点上的边就找不回来了。
- `build` 之后又 `push` 或 `pushedge`，之前的预处理就失效了，查询会报错，要重新 `build`。
- `build` 会检查三种情况：根没注册、一个点有两个父亲或有环、从根走不到全部点；都是报错，不崩。
- 没 `build` 就查 `father/depth/subsize/height/leafcount/dfn/preorder/postorder`，报错。
- `Tree` 只表示有根树，边只能父→子；无向、带权的图以后用图类。

#### 快读快写

`io` 是全局对象，直接当 `cin`/`cout` 用：

```cpp
int n, m;
io >> n >> m;
io << n + m << " " << "done" << "\n";
```

---

- **输入**：
  - 各种数字：`int`、`long long`、`unsigned`、`__int128` /`float`/`double`/`long double、

  - `char`、`char s[N]`、`string`、`bool`（按整数读，非 0 为 true）。
- **输出**：所有整数（含 `__int128`）、`float`/`double`/`long double`（默认 6 位小数，`io.setprecision(n)` 改）、`char`、`const char*`、`string`、`bool`。
- `bool` 默认输出 `1`/`0`；要输出 `Yes`/`No`，在 include 之前定义 `CYAN_FASTIO_BOOL_Yes`；要输出 `True`/`False`，定义 `CYAN_FASTIO_BOOL_True`；两个只能选一个。

```cpp
#define CYAN_FASTIO_BOOL_Yes 1
#include"libmain.hpp"
// 之后 io << true 就是 Yes
```

- 字节全部缓冲，程序结束时自动刷出（析构函数里 `flush`）。
- 和 `cout` 混用时，输出前先 `io.flush()`，否则 `io` 攒着的内容会排到最后。
- 只能用在文件/标准输入输出上，`freopen` 之后照样能用。

## 报错消息

| 消息                                                           | 触发                                                                     |
| -------------------------------------------------------------- | ------------------------------------------------------------------------ |
| `cyanlib:Invalid input.(in function"hp_add")`                  | 大整数输入不合法 / 除数为 0                                              |
| `cyanlib:Invalid call.(in class"cyan_que")`                    | 队列、栈用了不该有的操作                                                 |
| `cyanlib:Empty container.(in class"cyan_que")`                 | 空容器上 `pop`、读队头队尾                                               |
| `cyanlib:Invalid index.(in class"cyan_dqe")`                   | 下标越界或负数                                                           |
| `cyanlib:Invalid size.(in class"cyan_dqe")`                    | 构造时传了负的容量（按 0 处理）                                          |
| `cyanlib:The passed-in value (node) does not exist.`           | 树里用了没 `push` 过的节点（`pushedge`、`getson`、`build` 的根、各查询） |
| `cyanlib:The tree has not been built.`                         | 没 `build` 就查父亲、深度、子树、遍历等                                  |
| `cyanlib:The input is not a tree (multiple parents or cycle).` | 一个点有两个父亲，或者有环                                               |
| `cyanlib:The input is not a tree (disconnected).`              | 从 `build` 的根走不到全部点                                              |

## 这些文件是干什么的？

这里是一份表格：

| 文件名       | 作用                                        |
|:------------ | ------------------------------------------- |
| .gitignore   | 略                                          |
| ansiopen.hpp | 打开ANSI转义                                |
| CHANGELOG.md | 略                                          |
| EXAMPLE.cpp  | 示例代码                                    |
| FastIO.hpp   | 快读快写                                    |
| HEAD.hpp     | 一看就懂                                    |
| install.bat  | 在使用g++时，把头文件放到编译器头文件目录下 |
| libmain.hpp  | 主要文件，只include它即可                   |
| LICENSE      | 略                                          |
| README.md    | 略                                          |
| Tree.hpp     | 树                                          |

## 速度

Windows + MinGW g++ 16.2.0，`-O2`，每项跑 3 次取最快。数字只看相对差距

#### 容器（1e7 次操作）

| 操作                    | cyanlib | STL     | 比例  |
| ----------------------- | -------:| -------:| -----:|
| `cyan_que` 进队 + 出队  | 29.0 ms | 38.9 ms | 0.75× |
| `cyan_stc` 进栈 + 出栈  | 26.7 ms | 39.7 ms | 0.67× |
| `cyan_dqe` 尾进 + 头出  | 28.3 ms | 39.3 ms | 0.72× |
| `c_vector` 自动扩容赋值 | 66.7 ms | 51.3 ms | 1.30× |

三个容器都比 STL 快；`c_vector` 慢约 30%，慢在每次 `[]` 的越界/扩容检查，换来的是不用先 resize。

#### dsu（100 万点，合并 + 查找）

| 版本         | 时间     | 相对 STL |
| ------------ | --------:| --------:|
| `dsu<T>`     | 944.6 ms | 50×      |
| `fast_dsu`   | 17.7 ms  | 0.9×     |
| STL 手写数组 | 18.9 ms  | 1×       |

#### Tree（100 万点，chain）

| 操作       | `Tree<T>` | `fast_tree` | STL 手写 |
| ---------- | ---------:| -----------:| --------:|
| 建图       | 418.9 ms  | 7.7 ms      | 7.5 ms   |
| `build`    | 22.9 ms   | 22.6 ms     | 21.5 ms  |
| 查询 1e6×3 | 950.1 ms  | 16.8 ms     | 17.0 ms  |

random/star 的倍数同档：建图 17~64×，`build` 1.1~1.6×，查询 53~109×；`fast_tree` 都在 1× 左右。`Tree` 慢在建图和点查询的 `map<T,int>`，DFS 本身不慢。

#### 快读快写（500 万 int）

| 方式                  | 读      | 写      |
| --------------------- | -------:| -------:|
| `io`                  | 58 ms   | 101 ms  |
| `cin` / `cout` 关同步 | 627 ms  | 194 ms  |
| `scanf` / `printf`    | 3043 ms | 1024 ms |
| `cin` / `cout` 默认   | 6698 ms | 406 ms  |

`io` 读约为 `cin` 快读版的 11 倍、`scanf` 的 52 倍；写约为 `cout` 快读版的 2 倍、`printf` 的 10 倍。MinGW 的 `scanf`/`printf` 偏慢，Linux OJ 上差距会小一些。



## 程序退出码

当退出码为67670xx时，意味着你的蜜汁操作使得cyanLib除了问题

| 退出码  | 意义                                        |
| ------- | ------------------------------------------- |
| 6767000 | 保留/测试                                   |
| 6767001 | 你`#define IF_PRINT_ERROR_EXIT 1`并出发错误 |
| 6767002 | 你`#define ANSI_COLOR` 为一个不合法值       |



---

**广……告？**

${\LARGE\displaystyle \textcolor{#ee0563}{\fbox{\textcolor{#02eb2a}{\textbf{\textsf{！}}}}}\,\textcolor{#ed04c1}{\fbox{\textcolor{#9cf014}{\textbf{\textsf{c}}}}}\,\textcolor{#85f10c}{\fbox{\textcolor{#ee1055}{\textbf{\textsf{y}}}}}\,\textcolor{#08b2fb}{\fbox{\textcolor{#e7174e}{\textbf{\textsf{a}}}}}\,\textcolor{#1306e8}{\fbox{\textcolor{#fab000}{\textbf{\textsf{n}}}}}\,\textcolor{#e4f405}{\fbox{\textcolor{#7301f4}{\textbf{\textsf{L}}}}}\,\textcolor{#f45501}{\fbox{\textcolor{#04dff8}{\textbf{\textsf{i}}}}}\,\textcolor{#a9fc01}{\fbox{\textcolor{#fc0c99}{\textbf{\textsf{b}}}}}\,\textcolor{#ee5009}{\fbox{\textcolor{#0f5fef}{\textbf{\textsf{黄}}}}}\,\textcolor{#91fa0c}{\fbox{\textcolor{#f714f4}{\textbf{\textsf{金}}}}}\,\textcolor{#ed08b2}{\fbox{\textcolor{#17dbfc}{\textbf{\textsf{位}}}}}\,\textcolor{#f4044e}{\fbox{\textcolor{#03f76b}{\textbf{\textsf{置}}}}}\,\textcolor{#076ae6}{\fbox{\textcolor{#f9ea0e}{\textbf{\textsf{广}}}}}\,\textcolor{#ff2f06}{\fbox{\textcolor{#025ffb}{\textbf{\textsf{告}}}}}\,\textcolor{#82fa03}{\fbox{\textcolor{#0135ed}{\textbf{\textsf{位}}}}}\,\textcolor{#01f2ab}{\fbox{\textcolor{#f706b4}{\textbf{\textsf{招}}}}}\,\textcolor{#d1eb00}{\fbox{\textcolor{#0c05e7}{\textbf{\textsf{租}}}}}\,\textcolor{#06f4b4}{\fbox{\textcolor{#d413ec}{\textbf{\textsf{！}}}}}\,}$