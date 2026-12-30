# CPP-Chinese

一个整活 / 学习向的 **C++ 中文汉化头文件包**：为 C++ 标准库头文件提供对应的汉化版包装头。每个汉化版头内部已经 `#include` 了原始标准头并附带中文宏映射——**写代码时只需要包含汉化版头，不用再包含原始标准头**。

```cpp
#include <cppzh/iostream>
#include <cppzh/vector>
#include <cppzh/algorithm>

正在使用 命名空间 标准;

整型 主函数() {
    向量<整型> 数字 = {5, 1, 4, 2, 3};
    排序(数字.begin(), 数字.end());
    输出 << 数字[0] << 结尾换行;
    返回 0;
}
```

> `<cppzh/iostream>` 内部已经包含 `<iostream>`，`<cppzh/vector>` 内部已经包含 `<vector>`，`<cppzh/algorithm>` 内部已经包含 `<algorithm>`。

---

## 设计思路

- **模块化**：按标准库头文件拆分，一个汉化头对应一个（或一组）原始标准头，按需包含、减少宏污染。
- **只包含汉化版**：`#include <cppzh/vector>` 等价于 `#include <vector>` + 核心语言宏 + 向量相关宏 + 迭代器宏。
- **核心语言层独立**：`<cppzh/core>` 只包含语言关键字/类型/控制流/类与模板等宏，不引入任何标准库头；所有其他汉化头都会自动包含它。
- **自动处理依赖**：例如 `<cppzh/algorithm>` 自动包含 `<cppzh/utility>`（提供 `交换`、`对`、`移动` 等），各个容器头自动包含 `<cppzh/iterator>`（提供 `迭代器`、`开始`、`结束` 等）。
- **可选全量入口**：`<cppzh/all>` 一次引入全部模块；根目录的 `CPPChinese.h` 保留为旧版单头兼容垫片。
- **272 个中文宏映射**，覆盖语言关键字、STL 容器/算法、字符串与流、智能指针、异常、数学、并发与时间。
- 在 GCC 15.2（MSYS2 UCRT64）与 MSVC 14.44（Visual Studio 2022）的 C++20 模式下测试通过。
- 纯头文件、零依赖、MIT 协议。

---

## 目录结构

```text
CPP-Chinese/
├── include/
│   └── cppzh/              # 汉化版头文件包（推荐使用）
│       ├── core            # 核心语言关键字，无标准库依赖
│       ├── iostream        # 汉化版 <iostream>
│       ├── string          # 汉化版 <string>
│       ├── vector          # 汉化版 <vector>
│       ├── algorithm       # 汉化版 <algorithm>
│       ├── ...             # 其他标准库头对应的汉化版
│       └── all             # 一次性引入全部汉化模块
├── CPPChinese.h            # 旧版单头兼容入口（等价于 <cppzh/all>）
├── examples/
│   ├── hello.cpp           # 基础示例：只包含 <cppzh/iostream>、<cppzh/string>
│   └── stl_demo.cpp        # 进阶示例：只包含若干 cppzh 汉化头
├── tests/
│   ├── test_all.cpp        # 综合测试：只包含 cppzh 汉化头，覆盖全部模块
│   └── legacy_test.cpp     # 兼容入口测试
├── .gitignore
├── LICENSE
└── README.md
```

---

## 快速开始

### 环境要求

- 支持 **UTF-8 标识符** 的编译器：推荐 GCC 10+、Clang 12+、MSVC 2019+。
- 源文件保存为 **UTF-8** 编码（建议不带 BOM）；MSVC 必须加 `/utf-8`。
- 把仓库的 `include` 目录加入头文件搜索路径：GCC/Clang 用 `-Iinclude`，MSVC 用 `/Iinclude`。
- 示例使用 C++17；完整测试使用 C++20（`概念`、`协程等待`、`跨度` 等需要 C++20）。
- 使用线程相关词汇时，GCC/Clang 需加 `-pthread`。

### 只包含汉化版头文件

```cpp
// 不需要再写 #include <iostream> 或 #include <string>
#include <cppzh/iostream>
#include <cppzh/string>

正在使用 命名空间 标准;

浮点型 相除(浮点型 被除数, 浮点型 除数) {
    如果 (除数 == 0) {
        抛 "除数不能为 0";
    }
    返回 被除数 / 除数;
}

整型 主函数() {
    字符串 名字 = "小明";
    输出 << "你好，" << 名字 << "！" << 结尾换行;

    尝试 {
        输出 << "10 / 2 = " << 相除(10, 2) << 结尾换行;
        输出 << "1 / 0 = " << 相除(1, 0) << 结尾换行;
    } 捕获 (常量 字符* 异常对象) {
        错误输出 << "捕获到异常：" << 异常对象 << 结尾换行;
    }
    返回 0;
}
```

它展开后等价于普通 C++：

```cpp
#include <iostream>
#include <string>
using namespace std;

double division(double dividend, double divisor) {
    if (divisor == 0) {
        throw "除数不能为 0";
    }
    return dividend / divisor;
}

int main() {
    // ...
}
```

编译命令：

```bash
g++ -std=c++17 -Iinclude main.cpp -o main
```

```bat
cl /nologo /utf-8 /std:c++17 /EHsc /Iinclude main.cpp
```

### 按需引入更多模块

```cpp
#include <cppzh/iostream>
#include <cppzh/string>
#include <cppzh/vector>
#include <cppzh/map>
#include <cppzh/algorithm>
#include <cppzh/numeric>
#include <cppzh/memory>

正在使用 命名空间 标准;

向量<整型> 数字 = {5, 1, 4, 2, 3};
排序(数字.begin(), 数字.end());
输出 << "总和：" << 累加(数字.begin(), 数字.end(), 0) << 结尾换行;

映射<字符串, 整型> 库存 = {{"苹果", 3}, {"香蕉", 5}};
循环 (常量 自动& [名称, 数量] : 库存) {
    输出 << 名称 << "：" << 数量 << " 个" << 结尾换行;
}

自动 指针 = 创建共享指针<字符串>("智能指针也会说中文");
输出 << *指针 << 结尾换行;
```

完整示例见 [examples/hello.cpp](examples/hello.cpp) 与 [examples/stl_demo.cpp](examples/stl_demo.cpp)。

### 全量入口（可选）

如果懒得逐个头包含：

```cpp
#include <cppzh/all>   // 编译时 -Iinclude
```

或者继续使用旧版单头（保留兼容）：

```cpp
#include "CPPChinese.h"   // 编译时 -I.，且需保留仓库里的 include/ 目录
```

两者都会引入全部汉化模块（包括全部标准库头），适合玩票或测试；日常推荐按需包含 `<cppzh/xxx>`。

### chrono 命名空间提示

`秒`、`毫秒`、`持续时间`、`时间点`、`计时时钟` 等位于 `std::chrono`，需要额外写一句：

```cpp
#include <cppzh/chrono>

正在使用 命名空间 标准;
正在使用 命名空间 标准::chrono;
```

---

## 模块一览

| 汉化版头文件 | 内部引入的原始标准头 | 额外自动引入的汉化模块 | 说明 |
| --- | --- | --- | --- |
| `<cppzh/core>` | （无，纯语言关键字） | — | 不依赖任何标准库头文件；任何其他汉化头都会自动包含它。 |
| `<cppzh/cstddef>` | `<cstddef>` | — | 空值、大小/指针差类型等。 |
| `<cppzh/cassert>` | `<cassert>` | — | C 风格断言。 |
| `<cppzh/iostream>` | `<iostream>` | — | 控制台输入输出、宽字符流与流类型。 |
| `<cppzh/sstream>` | `<sstream>` | — | 在内存字符串上读写。 |
| `<cppzh/fstream>` | `<fstream>` | — | 文件输入输出。 |
| `<cppzh/iomanip>` | `<iomanip>` | — | 宽度、精度、填充与进制/浮点格式控制。 |
| `<cppzh/string>` | `<string>` | — | 字符串类型、转换函数与整行读取。 |
| `<cppzh/string_view>` | `<string_view>` | — | 只读字符串视图。 |
| `<cppzh/iterator>` | `<iterator>` | — | 迭代器类型与位置操作；各容器汉化头会自动包含本模块。 |
| `<cppzh/utility>` | `<utility>` | — | pair、swap、move、forward。 |
| `<cppzh/tuple>` | `<tuple>` | — | tuple 与 make_tuple。 |
| `<cppzh/array>` | `<array>` | `<cppzh/iterator>` | 定长数组 |
| `<cppzh/vector>` | `<vector>` | `<cppzh/iterator>` | 动态数组 |
| `<cppzh/deque>` | `<deque>` | `<cppzh/iterator>` | 双端队列 |
| `<cppzh/list>` | `<list>` | `<cppzh/iterator>` | 双向链表 |
| `<cppzh/forward_list>` | `<forward_list>` | `<cppzh/iterator>` | 单向链表 |
| `<cppzh/stack>` | `<stack>` | `<cppzh/iterator>` | 栈 |
| `<cppzh/queue>` | `<queue>` | `<cppzh/iterator>` | 普通队列与优先队列。 |
| `<cppzh/set>` | `<set>` | `<cppzh/iterator>` | set 与 multiset。 |
| `<cppzh/map>` | `<map>` | `<cppzh/iterator>` | map 与 multimap。 |
| `<cppzh/unordered_set>` | `<unordered_set>` | `<cppzh/iterator>` | unordered_set 与 unordered_multiset。 |
| `<cppzh/unordered_map>` | `<unordered_map>` | `<cppzh/iterator>` | unordered_map 与 unordered_multimap。 |
| `<cppzh/bitset>` | `<bitset>` | — | 位集 |
| `<cppzh/optional>` | `<optional>` | — | 可选值 |
| `<cppzh/variant>` | `<variant>` | — | 变体 |
| `<cppzh/any>` | `<any>` | — | 任意值 |
| `<cppzh/span>` | `<span>` | — | 连续视图 |
| `<cppzh/memory>` | `<memory>` | — | 智能指针与分配器 |
| `<cppzh/new>` | `<new>` | — | 分配失败异常类型。 |
| `<cppzh/exception>` | `<exception>` | — | std::exception。 |
| `<cppzh/stdexcept>` | `<stdexcept>` | `<cppzh/exception>` | 常用运行时/逻辑异常类型；自动包含 exception 模块。 |
| `<cppzh/typeinfo>` | `<typeinfo>` | — | bad_cast 等。 |
| `<cppzh/algorithm>` | `<algorithm>` | `<cppzh/utility>` | 排序、查找、变换等；自动包含 utility 模块（含 交换）。 |
| `<cppzh/numeric>` | `<numeric>` | — | 累加、递增填充、最大公约数、最小公倍数。 |
| `<cppzh/cmath>` | `<cmath>` + `<cstdlib>` | — | 绝对值、幂、开方、取整、三角函数等；内部同时包含 <cmath> 与 <cstdlib>。 |
| `<cppzh/chrono>` | `<chrono>` | — | 时间点、时钟与时长单位；使用时配合 `正在使用 命名空间 标准::chrono;`。 |
| `<cppzh/thread>` | `<thread>` | — | 线程对象、本线程与休眠。 |
| `<cppzh/mutex>` | `<mutex>` | — | 互斥量与锁守卫。 |
| `<cppzh/shared_mutex>` | `<shared_mutex>` | — | 共享互斥量 |
| `<cppzh/condition_variable>` | `<condition_variable>` | — | 条件变量 |
| `<cppzh/atomic>` | `<atomic>` | — | 原子类型 |
| `<cppzh/future>` | `<future>` | — | future、promise、async。 |
| `<cppzh/coroutine>` | `<coroutine>` | — | 仅转包 <coroutine>，没有额外中文词汇；配合核心中的 `协程等待/让出/返回` 使用。 |
| `<cppzh/random>` | `<random>` | — | 仅转包 <random>，没有额外中文词汇（例如 `标准::mt19937`）。 |

> 说明：`<cppzh/all>` 不在上表中，它会一次性包含以上全部模块。所有模块都会自动包含 `<cppzh/core>`。

---

## 各模块中文词汇速查

### `<cppzh/core>` —— 核心语言

内部不引入任何标准库头；任何 `<cppzh/xxx>` 都会自动包含本模块。

#### 基础类型与字面量

| 中文 | 英文 |
| --- | --- |
| `整型` | `int` |
| `浮点型` | `double` |
| `单精度浮点` | `float` |
| `字符` | `char` |
| `宽字符` | `wchar_t` |
| `字符8` | `char8_t` |
| `字符16` | `char16_t` |
| `字符32` | `char32_t` |
| `布尔` | `bool` |
| `空` | `void` |
| `真` | `true` |
| `假` | `false` |
| `空指针` | `nullptr` |
| `常量` | `const` |
| `常量表达式` | `constexpr` |
| `常量求值` | `consteval` |
| `常量初始化` | `constinit` |
| `自动` | `auto` |
| `短整型` | `short` |
| `长整型` | `long` |
| `有符号` | `signed` |
| `无符号` | `unsigned` |

#### 声明限定符与存储类别

| 中文 | 英文 |
| --- | --- |
| `静态` | `static` |
| `外部` | `extern` |
| `内联` | `inline` |
| `线程局部` | `thread_local` |
| `可变` | `mutable` |
| `易变` | `volatile` |
| `寄存器` | `register` |
| `显式` | `explicit` |
| `虚` | `virtual` |
| `友元` | `friend` |
| `覆盖` | `override` |
| `最终` | `final` |

#### 命名空间与模块

| 中文 | 英文 |
| --- | --- |
| `正在使用` | `using` |
| `命名空间` | `namespace` |
| `标准` | `std` |
| `模块` | `module` |
| `导出` | `export` |
| `导入` | `import` |

#### 控制流与跳转

| 中文 | 英文 |
| --- | --- |
| `如果` | `if` |
| `否则` | `else` |
| `当` | `while` |
| `循环` | `for` |
| `做` | `do` |
| `选择` | `switch` |
| `情况` | `case` |
| `默认` | `default` |
| `跳出` | `break` |
| `继续` | `continue` |
| `跳转` | `goto` |
| `返回` | `return` |
| `主函数` | `main` |

#### 异常与断言（语言关键字）

| 中文 | 英文 |
| --- | --- |
| `尝试` | `try` |
| `捕获` | `catch` |
| `抛` | `throw` |
| `无异常` | `noexcept` |
| `静态断言` | `static_assert` |

#### 类、对象与内存

| 中文 | 英文 |
| --- | --- |
| `类` | `class` |
| `结构体` | `struct` |
| `联合体` | `union` |
| `枚举` | `enum` |
| `公开` | `public` |
| `私有` | `private` |
| `保护` | `protected` |
| `模板` | `template` |
| `类型名` | `typename` |
| `类型定义` | `typedef` |
| `运算符` | `operator` |
| `本对象` | `this` |
| `声明类型` | `decltype` |
| `类型标识` | `typeid` |
| `大小` | `sizeof` |
| `对齐为` | `alignas` |
| `对齐值` | `alignof` |
| `新建` | `new` |
| `删除` | `delete` |
| `汇编` | `asm` |

#### 类型转换

| 中文 | 英文 |
| --- | --- |
| `静态转换` | `static_cast` |
| `动态转换` | `dynamic_cast` |
| `常量转换` | `const_cast` |
| `重解释转换` | `reinterpret_cast` |

#### 替代记号（逻辑/位运算关键字）

| 中文 | 英文 |
| --- | --- |
| `与` | `and` |
| `或` | `or` |
| `非` | `not` |
| `异或` | `xor` |
| `按位与` | `bitand` |
| `按位或` | `bitor` |
| `按位取反` | `compl` |
| `与赋值` | `and_eq` |
| `或赋值` | `or_eq` |
| `异或赋值` | `xor_eq` |
| `不等于` | `not_eq` |

#### C++20 概念与协程

| 中文 | 英文 |
| --- | --- |
| `概念` | `concept` |
| `要求` | `requires` |
| `协程等待` | `co_await` |
| `协程让出` | `co_yield` |
| `协程返回` | `co_return` |

### `<cppzh/cstddef>` —— 基础定义

内部引入：`<cstddef>`。

| 中文 | 英文 |
| --- | --- |
| `空值` | `NULL` |
| `大小类型` | `size_t` |
| `指针差类型` | `ptrdiff_t` |
| `空指针类型` | `nullptr_t` |

### `<cppzh/cassert>` —— 断言

内部引入：`<cassert>`。

| 中文 | 英文 |
| --- | --- |
| `断言` | `assert` |

### `<cppzh/iostream>` —— 标准输入输出流

内部引入：`<iostream>`。

| 中文 | 英文 |
| --- | --- |
| `输出` | `cout` |
| `输入` | `cin` |
| `错误输出` | `cerr` |
| `日志输出` | `clog` |
| `结尾换行` | `endl` |
| `输出流` | `ostream` |
| `输入流` | `istream` |
| `输入输出流` | `iostream` |
| `宽输出` | `wcout` |
| `宽输入` | `wcin` |
| `宽错误输出` | `wcerr` |
| `宽输出流` | `wostream` |
| `宽输入流` | `wistream` |

### `<cppzh/sstream>` —— 字符串流

内部引入：`<sstream>`。

| 中文 | 英文 |
| --- | --- |
| `字符串流` | `stringstream` |
| `字符串输入流` | `istringstream` |
| `字符串输出流` | `ostringstream` |

### `<cppzh/fstream>` —— 文件流

内部引入：`<fstream>`。

| 中文 | 英文 |
| --- | --- |
| `文件流` | `fstream` |
| `文件输入流` | `ifstream` |
| `文件输出流` | `ofstream` |

### `<cppzh/iomanip>` —— 格式化输出

内部引入：`<iomanip>`。

| 中文 | 英文 |
| --- | --- |
| `设置宽度` | `setw` |
| `设置精度` | `setprecision` |
| `设置填充` | `setfill` |
| `定点` | `fixed` |
| `科学计数` | `scientific` |
| `十六进制` | `hex` |
| `十进制` | `dec` |
| `八进制` | `oct` |

### `<cppzh/string>` —— 字符串

内部引入：`<string>`。

| 中文 | 英文 |
| --- | --- |
| `字符串` | `string` |
| `宽字符串` | `wstring` |
| `字符串8` | `u8string` |
| `字符串16` | `u16string` |
| `字符串32` | `u32string` |
| `转字符串` | `to_string` |
| `转宽字符串` | `to_wstring` |
| `字符串转整型` | `stoi` |
| `字符串转长整型` | `stol` |
| `字符串转长长整型` | `stoll` |
| `字符串转无符号整型` | `stoul` |
| `字符串转无符号长长整型` | `stoull` |
| `字符串转浮点型` | `stod` |
| `字符串转单精度浮点` | `stof` |
| `读取行` | `getline` |

### `<cppzh/string_view>` —— 字符串视图

内部引入：`<string_view>`。

| 中文 | 英文 |
| --- | --- |
| `字符串视图` | `string_view` |
| `宽字符串视图` | `wstring_view` |

### `<cppzh/iterator>` —— 迭代器

内部引入：`<iterator>`。

| 中文 | 英文 |
| --- | --- |
| `迭代器` | `iterator` |
| `常量迭代器` | `const_iterator` |
| `反向迭代器` | `reverse_iterator` |
| `常量反向迭代器` | `const_reverse_iterator` |
| `开始` | `begin` |
| `结束` | `end` |
| `下一个` | `next` |
| `上一个` | `prev` |
| `距离` | `distance` |
| `前进` | `advance` |
| `尾部插入器` | `back_inserter` |
| `插入器` | `inserter` |

### `<cppzh/utility>` —— 工具

内部引入：`<utility>`。

| 中文 | 英文 |
| --- | --- |
| `对` | `pair` |
| `交换` | `swap` |
| `移动` | `move` |
| `转发` | `forward` |
| `创建对` | `make_pair` |

### `<cppzh/tuple>` —— 元组

内部引入：`<tuple>`。

| 中文 | 英文 |
| --- | --- |
| `元组` | `tuple` |
| `创建元组` | `make_tuple` |

### `<cppzh/array>` —— 定长数组

内部引入：`<array>`；自动包含：`<cppzh/iterator>`。

| 中文 | 英文 |
| --- | --- |
| `数组` | `array` |

### `<cppzh/vector>` —— 动态数组

内部引入：`<vector>`；自动包含：`<cppzh/iterator>`。

| 中文 | 英文 |
| --- | --- |
| `向量` | `vector` |

### `<cppzh/deque>` —— 双端队列

内部引入：`<deque>`；自动包含：`<cppzh/iterator>`。

| 中文 | 英文 |
| --- | --- |
| `双端队列` | `deque` |

### `<cppzh/list>` —— 双向链表

内部引入：`<list>`；自动包含：`<cppzh/iterator>`。

| 中文 | 英文 |
| --- | --- |
| `双向链表` | `list` |

### `<cppzh/forward_list>` —— 单向链表

内部引入：`<forward_list>`；自动包含：`<cppzh/iterator>`。

| 中文 | 英文 |
| --- | --- |
| `单向链表` | `forward_list` |

### `<cppzh/stack>` —— 栈

内部引入：`<stack>`；自动包含：`<cppzh/iterator>`。

| 中文 | 英文 |
| --- | --- |
| `栈` | `stack` |

### `<cppzh/queue>` —— 队列

内部引入：`<queue>`；自动包含：`<cppzh/iterator>`。

| 中文 | 英文 |
| --- | --- |
| `队列` | `queue` |
| `优先队列` | `priority_queue` |

### `<cppzh/set>` —— 有序集合

内部引入：`<set>`；自动包含：`<cppzh/iterator>`。

| 中文 | 英文 |
| --- | --- |
| `集合` | `set` |
| `多重集合` | `multiset` |

### `<cppzh/map>` —— 有序映射

内部引入：`<map>`；自动包含：`<cppzh/iterator>`。

| 中文 | 英文 |
| --- | --- |
| `映射` | `map` |
| `多重映射` | `multimap` |

### `<cppzh/unordered_set>` —— 无序集合

内部引入：`<unordered_set>`；自动包含：`<cppzh/iterator>`。

| 中文 | 英文 |
| --- | --- |
| `无序集合` | `unordered_set` |
| `无序多重集合` | `unordered_multiset` |

### `<cppzh/unordered_map>` —— 无序映射

内部引入：`<unordered_map>`；自动包含：`<cppzh/iterator>`。

| 中文 | 英文 |
| --- | --- |
| `无序映射` | `unordered_map` |
| `无序多重映射` | `unordered_multimap` |

### `<cppzh/bitset>` —— 位集

内部引入：`<bitset>`。

| 中文 | 英文 |
| --- | --- |
| `位集` | `bitset` |

### `<cppzh/optional>` —— 可选值

内部引入：`<optional>`。

| 中文 | 英文 |
| --- | --- |
| `可选` | `optional` |

### `<cppzh/variant>` —— 变体

内部引入：`<variant>`。

| 中文 | 英文 |
| --- | --- |
| `变体` | `variant` |

### `<cppzh/any>` —— 任意值

内部引入：`<any>`。

| 中文 | 英文 |
| --- | --- |
| `任意` | `any` |

### `<cppzh/span>` —— 连续视图

内部引入：`<span>`。

| 中文 | 英文 |
| --- | --- |
| `跨度` | `span` |

### `<cppzh/memory>` —— 智能指针与分配器

内部引入：`<memory>`。

| 中文 | 英文 |
| --- | --- |
| `唯一指针` | `unique_ptr` |
| `共享指针` | `shared_ptr` |
| `弱指针` | `weak_ptr` |
| `创建唯一指针` | `make_unique` |
| `创建共享指针` | `make_shared` |
| `分配器` | `allocator` |

### `<cppzh/new>` —— 动态内存分配

内部引入：`<new>`。

| 中文 | 英文 |
| --- | --- |
| `分配失败` | `bad_alloc` |

### `<cppzh/exception>` —— 异常基类

内部引入：`<exception>`。

| 中文 | 英文 |
| --- | --- |
| `异常` | `exception` |

### `<cppzh/stdexcept>` —— 标准异常

内部引入：`<stdexcept>`；自动包含：`<cppzh/exception>`。

| 中文 | 英文 |
| --- | --- |
| `运行时错误` | `runtime_error` |
| `逻辑错误` | `logic_error` |
| `无效参数` | `invalid_argument` |
| `越界` | `out_of_range` |
| `长度错误` | `length_error` |
| `定义域错误` | `domain_error` |
| `范围错误` | `range_error` |
| `上溢错误` | `overflow_error` |
| `下溢错误` | `underflow_error` |

### `<cppzh/typeinfo>` —— 类型信息

内部引入：`<typeinfo>`。

| 中文 | 英文 |
| --- | --- |
| `转换失败` | `bad_cast` |

### `<cppzh/algorithm>` —— 算法

内部引入：`<algorithm>`；自动包含：`<cppzh/utility>`。

| 中文 | 英文 |
| --- | --- |
| `排序` | `sort` |
| `稳定排序` | `stable_sort` |
| `反转` | `reverse` |
| `查找` | `find` |
| `条件查找` | `find_if` |
| `计数` | `count` |
| `条件计数` | `count_if` |
| `最小` | `min` |
| `最大` | `max` |
| `最小元素` | `min_element` |
| `最大元素` | `max_element` |
| `复制` | `copy` |
| `填充` | `fill` |
| `变换` | `transform` |
| `移除` | `remove` |
| `条件移除` | `remove_if` |
| `去重` | `unique` |
| `下界` | `lower_bound` |
| `上界` | `upper_bound` |
| `二分查找` | `binary_search` |
| `合并` | `merge` |
| `洗牌` | `shuffle` |
| `旋转` | `rotate` |
| `全部满足` | `all_of` |
| `任意满足` | `any_of` |
| `均不满足` | `none_of` |
| `逐个处理` | `for_each` |

### `<cppzh/numeric>` —— 数值算法

内部引入：`<numeric>`。

| 中文 | 英文 |
| --- | --- |
| `累加` | `accumulate` |
| `递增填充` | `iota` |
| `最大公约数` | `gcd` |
| `最小公倍数` | `lcm` |

### `<cppzh/cmath>` —— 数学函数

内部引入：`<cmath>` + `<cstdlib>`。

| 中文 | 英文 |
| --- | --- |
| `绝对值` | `abs` |
| `平方根` | `sqrt` |
| `幂` | `pow` |
| `向下取整` | `floor` |
| `向上取整` | `ceil` |
| `四舍五入` | `round` |
| `对数` | `log` |
| `常用对数` | `log10` |
| `指数` | `exp` |
| `正弦` | `sin` |
| `余弦` | `cos` |
| `正切` | `tan` |

### `<cppzh/chrono>` —— 时间与时长

内部引入：`<chrono>`。

| 中文 | 英文 |
| --- | --- |
| `持续时间` | `duration` |
| `时间点` | `time_point` |
| `计时时钟` | `steady_clock` |
| `高精度时钟` | `high_resolution_clock` |
| `系统时钟` | `system_clock` |
| `毫秒` | `milliseconds` |
| `秒` | `seconds` |
| `分钟` | `minutes` |
| `小时` | `hours` |

### `<cppzh/thread>` —— 线程

内部引入：`<thread>`。

| 中文 | 英文 |
| --- | --- |
| `线程` | `thread` |
| `本线程` | `this_thread` |
| `休眠` | `sleep_for` |
| `休眠至` | `sleep_until` |

### `<cppzh/mutex>` —— 互斥量

内部引入：`<mutex>`。

| 中文 | 英文 |
| --- | --- |
| `互斥量` | `mutex` |
| `递归互斥量` | `recursive_mutex` |
| `锁守卫` | `lock_guard` |
| `唯一锁` | `unique_lock` |
| `作用域锁` | `scoped_lock` |

### `<cppzh/shared_mutex>` —— 共享互斥量

内部引入：`<shared_mutex>`。

| 中文 | 英文 |
| --- | --- |
| `共享互斥量` | `shared_mutex` |

### `<cppzh/condition_variable>` —— 条件变量

内部引入：`<condition_variable>`。

| 中文 | 英文 |
| --- | --- |
| `条件变量` | `condition_variable` |

### `<cppzh/atomic>` —— 原子类型

内部引入：`<atomic>`。

| 中文 | 英文 |
| --- | --- |
| `原子` | `atomic` |

### `<cppzh/future>` —— 异步与未来

内部引入：`<future>`。

| 中文 | 英文 |
| --- | --- |
| `未来` | `future` |
| `承诺` | `promise` |
| `异步` | `async` |

---

## 使用限制与注意事项

1. **只是宏替换，不是新语言**
   - 本项目没有修改编译器，也不做语法分析；中文词只是被预处理器替换成对应英文记号。
   - **只映射了速查表里列出的固定词汇，不会自动翻译任意标识符**。标准库成员函数仍保持英文：`数字.push_back(1)`、`数字.size()`、`数字.empty()`。
   - 同一个英文词在不同语境下中文叫法不同时，只映射到一个中文名。

2. **按模块生效**
   - 每个汉化头只定义自己模块与 `core` 的宏（及自动依赖的模块）。例如只包含 `<cppzh/iostream>` 时不会拥有 `向量` 宏；要用 `向量` 请再包含 `<cppzh/vector>`。
   - 已封装进 `<cppzh/xxx>` 的标准头（见「模块一览」）不需要再手动包含原始头。
   - 尚未封装的标准头（例如 `<regex>`）仍需自行包含，或按贡献指南新增一个转包/映射头。

3. **标点仍使用英文半角**
   - 分号 `;`、括号 `()`、花括号 `{}`、尖括号 `<>`、冒号 `:` 等语法符号不能用中文全角符号替代。
   - 想玩的话可以自己写 `#define 分号 ;`，但代码里仍要手打“分号”这个词。

4. **预处理指令不翻译**
   - `#include`、`#define`、`#ifndef`、`#pragma` 等必须保持英文。

5. **字符串与注释里的中文不会被替换**
   - 例如 `"正在使用 命名空间 标准"` 只是普通字符串。

6. **宏名是全局的，可能与自定义中文标识符冲突**
   - 例如你定义了 `整型 大小 = 10;`，其中的 `大小` 会被展开成 `sizeof` 而报错。
   - 解决办法：换一个名字；在 include 之后 `#undef 大小` 取消对应宏；或者只复制需要的 `#define` 到自己的头文件。

7. **标准命名空间与 chrono**
   - 大部分映射（如 `字符串`、`向量`、`排序`）配合 `正在使用 命名空间 标准;` 使用。
   - `秒`、`毫秒`、`持续时间`、`时间点`、`计时时钟` 等位于 `std::chrono`，需要 `正在使用 命名空间 标准::chrono;`。
   - `本线程`、`休眠`、`休眠至` 对应 `std::this_thread` 命名空间及其成员。

8. **C++ 标准与编译器差异**
   - `概念`、`要求`、`常量求值`、`常量初始化`、`字符8`、`字符串8`、`跨度` 等需要 C++20。
   - `协程等待`、`协程让出`、`协程返回` 需要 C++20 协程支持；`模块`、`导出`、`导入` 需要编译器的 C++20 模块支持，不能直接用于普通单文件程序。
   - `寄存器`（`register`）自 C++17 起已被移除，只对旧标准或旧代码有意义。
   - `汇编`（`asm`）的支持取决于编译器与平台。
   - `宽字符`、`字符串16`、`字符串32` 等与平台 `wchar_t` 宽度、编译器支持有关。

9. **编码与终端**
   - 源文件必须为 UTF-8；MSVC 记得加 `/utf-8`。
   - 终端代码页可能影响中文输出显示；程序里的中文字符串是 UTF-8 字节。

10. **异常处理**
    - `抛` 抛出的异常如果没有被 `尝试 / 捕获` 包住，程序会直接终止。

---

## 编译与运行测试

Linux / MSYS2（GCC）：

```bash
# 综合测试（只包含 <cppzh/*>，不直接包含任何原始标准头）
g++ -std=c++20 -Wall -Wextra -Werror -pthread -Iinclude tests/test_all.cpp -o test_all
./test_all

# 兼容入口测试
g++ -std=c++20 -Wall -Wextra -Werror -I. tests/legacy_test.cpp -o legacy_test
./legacy_test

# 示例
g++ -std=c++17 -Wall -Wextra -Werror -Iinclude examples/hello.cpp -o hello && ./hello
g++ -std=c++17 -Wall -Wextra -Werror -Iinclude examples/stl_demo.cpp -o stl_demo && ./stl_demo
```

Windows（MSVC 开发者命令提示符）：

```bat
cl /nologo /utf-8 /std:c++20 /EHsc /W4 /Iinclude tests\test_all.cpp /Fe:test_all.exe
test_all.exe

cl /nologo /utf-8 /std:c++20 /EHsc /W4 /I. tests\legacy_test.cpp /Fe:legacy_test.exe
legacy_test.exe
```

以上命令已在本地 GCC 与 MSVC 环境验证通过，配置 CI 时可原样用作构建脚本。

---

## 如何继续更新 / 参与贡献

欢迎 Issue 提需求或 Fork 后提 Pull Request。新增一个标准库汉化头很简单：

1. 在 `include/cppzh/` 下新建以原始标准头命名的文件（无扩展名），**开头先包含原始标准头**，再包含 `core` 与所需依赖模块，最后写 `#define 中文 英文`：
   ```cpp
   #pragma once
   // cppzh/deque —— 汉化版 <deque>
   #include <deque>

   #include "core"
   #include "iterator"

   #define 双端队列 deque
   ```
   （仓库里已有 `<cppzh/deque>`，这里只是示范写法。）
2. 把新模块加入 `include/cppzh/all`，并在 [tests/test_all.cpp](tests/test_all.cpp) 中补上使用测试。
3. 更新本 README 的「模块一览」与速查表。
4. 如果新增的是纯语言关键字，放进 `include/cppzh/core` 即可。
5. 运行 GCC 与 MSVC 测试，确认通过后提交 PR。

如果你希望让 AI 助手继续维护这个仓库，可以：
- 本地 `git clone` 后把仓库路径与需求交给助手（推荐，凭证不离开本机）；
- 或创建一个 **fine-grained PAT**，只授权本仓库的 `Contents: Read and write`（更新工作流还需要 `Workflows: Read and write`），用完及时吊销；
- 也可以只让助手输出补丁或完整文件，由你手动提交。

## 许可证

本项目基于 [MIT License](LICENSE) 开源。
