# cyanlib

这是一个收录了算法竞赛常用功能的库

**用法示例和期望输出全在 [EXAMPLE.cpp](EXAMPLE.cpp) 里**

## 功能

| 接口                                             | 作用                                                         |
| ------------------------------------------------ | ------------------------------------------------------------ |
| `hp_add(a, b)` / `hp_sub(a, b)` / `hp_mul(a, b)` | 高精度加、减、乘，`a`、`b` 都是 `string`，位数不限，可带负号 |
| `hp_div(a, b)`                                   | 高精除低精，`b` 是 `int`                                     |
| `hp_div_hh(a, b)`                                | 高精除高精，两个都是 `string`                                |
| `isnum(s)`                                       | 判 `s` 是不是合法写法，1 合法 / 0 不合法                     |
| `pte(s)`                                         | 往终端打一行红字                                             |
| `cyan_que<T>`                                    | 队列（先进先出）                                             |
| `cyan_stc<T>`                                    | 栈（后进先出）                                               |
| `cyan_dqe<T>`                                    | 双端队列（两头都能进出）                                     |
| `c_vector<T>`                                    | 不用给大小的数组，下标越界自动翻倍                           |
| `dsu<T>`                                         | 并查集，值直接丢进去，不用离散化                             |
| `Tree<T>`                                        | 有根树                                                      |
| `io`                                             | 快读快写对象，当 `cin`/`cout` 用                             |

## 常见的问题

1. 高精度的参数不要用-0，带前导零或正号的数字

2. 容器不传最大大小可以自动扩容但是会变慢（1e7次操作慢了2.6倍）且内存峰值会增加，超过传入最大大小会自动扩容

3. 树里同一个值不要 `push` 两次，会覆盖编号，之前连的边就挂了

4. 快读快写和 `cout` 混用要手动 `io.flush()`，不然输出顺序会乱

## 怎么用

`HEAD.hpp`、`ansiopen.hpp`、`FastIO.hpp`、`libmain.hpp`、`Tree.hpp` 放同一目录（`Tree.hpp` 只依赖 `HEAD.hpp`），然后：

```cpp
#include"libmain.hpp"
#include"Tree.hpp"
```

```
g++ -std=c++23 -O2 main.cpp -o main
```

`#include<bits/stdc++.h>`、`using namespace std` 都是现成的，不用再写。C++17 以下编译不过。**所有头文件都只在一个 `.cpp` 里 include 一次**，它们没有包含保护。

嫌麻烦可以双击install.bat，直接用尖括号

**特别的：** devc++使用内置的硬编码的目录，install.bat双无效，需要手动放进目录（并且5.11附带的编译器不能用c++17）

## 高精度

数字必须是规范写法，否则报错：

| 可以                                            | 不行                                              |
| ----------------------------------------------- | ------------------------------------------------- |
| `"0"` `"123"` `"-123"` `"99999999999999999999"` | `"007"`（前导零） `"-0"` `"+3"` `""` `"-"` `"1a"` |

- 返回值同样规范：没有前导零，结果是 0 就返回 `"0"`。
- **除法向零取整**，余数丢掉：`100/8` 得 `12`，`-7/2` 得 `-3`。
- 输入不合法、或除数为 0 时，打一行红字，**返回空串 `""`**，程序不中断。所以算完要判：

```cpp
string c = hp_add(a, b);
if(c.empty()){ /* 输入有问题 */ }
```

## 容器

三个类都是 `template<class T>`，元素类型只要**能默认构造**就行（`int`、`long long`、`pair`、`string`、普通 `struct`）。

构造时传“最多同时装几个”，传够了就一次都不扩容：

```cpp
cyan_que<int> q(1000005);
```

不传也能用，默认按 16 个准备，装不下会自动扩容（会慢一些）。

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

对照 `std`：`push`→`push`，`front`/`top`→`front`/`top`，`pop`→`pop`，`pu_f`/`pu_b`→`push_front`/`push_back`，`po_f`/`po_b`→`pop_front`/`pop_back`，`g_f`/`g_b`→`front`/`back`。

- `front()`、`top()`、`g_f()`、`g_b()`、`[]` 返回的都是引用，能直接改：`q.front() += 1;`
- 报错的操作会报错，什么都不做，数据不会被改坏。
- **空容器上 `pop`、读队头队尾**，**下标越界或负数**，**构造时传负的容量**，都只报错，不崩、数据也不变。
- `clear()` 保留容量，多组数据可以反复用。
- 内存约 `(容量 + 16) × sizeof(T)`，`cyan_que<int>` 传 100 万大约 4 MB。

## c_vector

不用给大小，声明完直接当下标用，越界自动翻倍扩容：

```cpp
c_vector<int> x;
x[0] = 10;
x[5] = 60;      //自动扩容，中间的 x[1]~x[4] 是 0
```

- 没赋过值的格子是默认值（`int` 就是 0），拿来当桶、计数最省事，不用先算最大值。
- `size()` 是当前开出来的格子数，不是“用过几个下标”。
- 下标不能是负数；`clear()` 清空。
- 元素类型同样要能默认构造。

## dsu

并查集，值直接丢进去，不用先离散化成编号；`int`、`long long`、`string`、`pair` 都行。

| 方法          | 说明                                                                       |
| ------------- | --------------------------------------------------------------------------:|
| `merge(x, y)` | 合并两个集合，成功返回 `true`，本来就在一起返回 `false`                    |
| `same(x, y)`  | 是否同一集合；任一方没出现过返回 `false`（**不会新建**）                   |
| `find(x)`     | 返回 `x` 所在集合的根节点；`x` 没出现过会新建一个只含它的集合（返回x本身） |

路径压缩 + 按秩合并，平均接近 O(1)。

- `T` 要能用 `map` 比较、能默认构造。
- 内存约 `(元素个数 + 16) × 8 字节`，另加一个 `map`。

## Tree

有根树，节点值直接丢进去，内部自动转成编号，所有可以默认构造的类型都行。边只能父→子。

```cpp
Tree<int> t;
for (int i = 1; i <= n; i++)t.push(i);
for (int i = 2; i <= n; i++)t.pushedge(fa[i], i);   //fa[i] 是 i 的父亲
t.build(1);                                          //以 1 为根预处理

cout << t.depth(x) << " " << t.subsize(x) << "\n";
for (int x : t.preorder())cout << x << " ";
```

| 方法             | 说明                                                       |
| ---------------- | ---------------------------------------------------------- |
| `push(x)`        | 注册一个节点                                               |
| `pushedge(a, b)` | 连一条 `a -> b` 的边，`a` 是父亲，`b` 是儿子               |
| `getson(x)`      | 返回 `x` 的儿子（返回的是值）                              |
| `build(root)`    | 以 `root` 为根预处理，O(n)，之后 `father/depth/subsize/height/leafcount/dfn/preorder/postorder` 才能用 |
| `father(x)`      | 父亲；根返回根自己                                         |
| `depth(x)`       | 深度，根是 0                                               |
| `subsize(x)`     | 子树大小                                                   |
| `height()`       | 树高（边数），单点树是 0                                   |
| `leafcount()`    | 叶子数                                                     |
| `dfn(x)`         | 先序编号，0 到 n-1；子树区间是 `[dfn(x), dfn(x)+subsize(x)-1]` |
| `preorder()`     | 先序序列（返回的是值）                                     |
| `postorder()`    | 后序序列（返回的是值）                                     |
| `clear()`        | 清空，多组数据可以反复用                                   |
| `size()`         | 节点数                                                     |
| `empty()`        | 判空                                                       |
| `has(x)`         | 有没有注册过这个值                                         |

- 节点必须先用 `push` 过，`pushedge` 和 `getson` 遇到没注册的值会报错。
- 同一个值 `push` 两次会覆盖编号，之前连在这个节点上的边就找不回来了。
- `build` 之后又 `push` 或 `pushedge`，之前的预处理就失效了，查询会报错，要重新 `build`。
- `build` 会检查三种情况：根没注册、一个点有两个父亲或有环、从根走不到全部点；都是报错，不崩。
- 没 `build` 就查 `father/depth/subsize/height/leafcount/dfn/preorder/postorder`，报错。
- `Tree` 只表示有根树，边只能父→子；无向、带权的图以后用图类。

## 快读快写

`io` 是全局对象，直接当 `cin`/`cout` 用：

```cpp
int n, m;
io >> n >> m;
io << n + m << " " << "done" << "\n";
```

- **输入**：`int`、`long long`、`unsigned`、`char`（跳空白）、`float`、`double`、`string`（按空白切）。
- **输出**：整数、`char`、`const char*`、`string`；**浮点没有重载**，`io << 3.14` 不报错，但只写进去一个乱码字节，别这么写。
- 字节全部缓冲，程序结束时自动刷出（析构函数里 `flush`）。
- 和 `cout` 混用时，输出前先 `io.flush()`，否则 `io` 攒着的内容会排到最后。
- 只能用在文件/标准输入输出上，`freopen` 之后照样能用。

## 报错消息

| 消息                                           | 触发                            |
| ---------------------------------------------- | ------------------------------- |
| `cyanlib:Invalid input.(in function"hp_add")`  | 大整数输入不合法 / 除数为 0     |
| `cyanlib:Invalid call.(in class"cyan_que")`    | 队列、栈用了不该有的操作        |
| `cyanlib:Empty container.(in class"cyan_que")` | 空容器上 `pop`、读队头队尾      |
| `cyanlib:Invalid index.(in class"cyan_dqe")`   | 下标越界或负数                  |
| `cyanlib:Invalid size.(in class"cyan_dqe")`    | 构造时传了负的容量（按 0 处理） |
| `cyanlib:The passed-in value (node) does not exist.` | 树里用了没 `push` 过的节点（`pushedge`、`getson`、`build` 的根、各查询） |
| `cyanlib:The tree has not been built.` | 没 `build` 就查父亲、深度、子树、遍历等 |
| `cyanlib:The input is not a tree (multiple parents or cycle).` | 一个点有两个父亲，或者有环 |
| `cyanlib:The input is not a tree (disconnected).` | 从 `build` 的根走不到全部点 |

都是红色，括号里是具体函数名或类名。

## 报错后要不要退出

默认只输出红色报错信息、接着跑。想让第一次报错就停下来（本地调试用），在 `#include"libmain.hpp"` **之前**加一行：

```cpp
#define IF_PRINT_ERROR_EXIT 1
#include"libmain.hpp"
```

打开后，库里所有报错（大整数、容器、下标、负容量、树）打完红字就 `exit(0)`；`pte` 就是库内报错用的那个函数，所以自己调 `pte` 也会退。交题前改回 `0` 或把这行删掉。
