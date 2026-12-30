# CPP-Chinese

[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)
[![CI](https://github.com/PastEvents/CPP-Chinese/actions/workflows/ci.yml/badge.svg)](https://github.com/PastEvents/CPP-Chinese/actions/workflows/ci.yml)

C++ 中文化头文件：通过中文宏映射，让 C++ 代码可以使用中文关键字与常用标准库名称。

本项目的头文件按标准库头拆分。每个 `<cppzh/xxx>` 汉化头内部会先包含对应的原版标准头，再提供中文映射——**使用时只需要包含汉化版头，无需再手动包含原版头**。

```cpp
#include <cppzh/iostream>
#include <cppzh/vector>
#include <cppzh/algorithm>

正在使用 命名空间 标准;

整型 主函数() {
    向量<整型> 数字 = {5, 1, 4, 2, 3};
    排序(数字.begin(), 数字.end());
    输出 << 数字.front() << 结尾换行;
    返回 0;
}
```

## 特性

- **纯头文件、零依赖**：只需把 `include` 加入头文件搜索路径。
- **模块化**：一个汉化头对应一个标准库头，按需包含，仅引入所需的宏。
- **只包含汉化版即可**：`<cppzh/vector>` 已内部包含 `<vector>`，并自动带上 `core` 与 `iterator`。
- **核心语言层独立**：`<cppzh/core>` 不包含任何标准库头，提供语言关键字、类型、控制流、类与模板等映射，其他模块自动包含它。
- **标准 C++**：只是宏替换，不修改编译器、不需要额外构建步骤。

## 环境要求

- 支持 UTF-8 标识符的编译器：GCC 10+、Clang 12+ 或 MSVC 2019+。
- 源文件保存为 UTF-8；MSVC 必须加 `/utf-8`。
- 编译时把仓库的 `include` 目录加入搜索路径：`-Iinclude`（MSVC 用 `/Iinclude`）。
- 语言核心与示例兼容 C++17；`概念`、`要求`、`常量求值`、`常量初始化`、`协程等待/让出/返回`、`字符8`、`跨度` 等需要 C++20。
- 使用线程相关词汇时，GCC/Clang 需要加 `-pthread`。

## 快速开始

```cpp
#include <cppzh/iostream>
#include <cppzh/string>

正在使用 命名空间 标准;

整型 主函数() {
    字符串 名字 = "世界";
    输出 << "你好，" << 名字 << "！" << 结尾换行;
    返回 0;
}
```

```bash
g++ -std=c++17 -Iinclude main.cpp -o main
./main
```

```bat
cl /nologo /utf-8 /std:c++17 /EHsc /Iinclude main.cpp
```

上面没有写 `#include <iostream>` 或 `#include <string>`，它们分别由 `<cppzh/iostream>`、`<cppzh/string>` 在内部引入。

更多示例见 [examples/hello.cpp](examples/hello.cpp) 和 [examples/stl_demo.cpp](examples/stl_demo.cpp)。

## 目录

```text
CPP-Chinese/
├── include/cppzh/     # 汉化版头文件（推荐使用）
├── examples/          # 示例程序
├── tests/test_all.cpp # 综合测试
├── .gitignore
├── LICENSE
└── README.md
```

## 模块

`include/cppzh/` 下的文件名与对应的标准库头同名，加上 `cppzh/` 前缀即可：

| 分类 | 可用头文件 |
| --- | --- |
| 核心与基础 | `core`、`cstddef`、`cassert` |
| 输入输出 | `iostream`、`sstream`、`fstream`、`iomanip` |
| 字符串与迭代器 | `string`、`string_view`、`iterator` |
| 容器与工具 | `utility`、`tuple`、`array`、`vector`、`deque`、`list`、`forward_list`、`stack`、`queue`、`set`、`map`、`unordered_set`、`unordered_map`、`bitset`、`optional`、`variant`、`any`、`span` |
| 内存与异常 | `memory`、`stdexcept` |
| 算法与数学 | `algorithm`、`numeric`、`cmath` |
| 时间与并发 | `chrono`、`thread`、`mutex`、`shared_mutex`、`condition_variable`、`atomic`、`future` |

说明：

- 每个模块提供的中文词汇直接写在对应头文件中，文件很短，打开即可查阅。例如 [include/cppzh/vector](include/cppzh/vector) 定义 `向量`，[include/cppzh/algorithm](include/cppzh/algorithm) 定义 `排序`、`查找` 等。
- 自动依赖：所有模块都包含 `core`；容器模块自动包含 `iterator`；`algorithm` 自动包含 `utility`；`stdexcept` 同时提供来自 `<exception>`、`<new>`、`<typeinfo>` 的标准异常类型映射。
- `<cppzh/chrono>` 中的词汇位于 `std::chrono`，需要额外写 `正在使用 命名空间 标准::chrono;`。
- 未提供封装的标准库设施（例如 `<random>`）直接包含对应原版头即可。

## 使用限制

- **只是宏替换**：不是新语言，也不会自动翻译任意标识符。只映射各头文件中列出的词汇；标准库成员函数保持英文，例如 `数字.push_back(1)`、`数字.size()`。
- **按模块生效**：只包含 `<cppzh/iostream>` 时不会拥有 `向量` 等容器词汇，需要时包含对应模块。
- **标点与预处理指令不翻译**：分号、括号、花括号等语法符号以及 `#include`、`#define` 等预处理指令保持英文。
- **字符串与注释不替换**：字符串字面量、注释中的中文不会被当作宏名展开。
- **宏是全局名称**：如果与自定义中文标识符冲突，请改名或 `#undef` 对应宏（例如 `整型 大小 = 10;` 中的 `大小` 会展开为 `sizeof`）。
- **标准差异**：C++20 词汇需在 C++20 模式下使用；不同编译器对协程、字符类型等的支持程度请参考各自文档。

## 测试

```bash
g++ -std=c++20 -Wall -Wextra -Werror -pthread -Iinclude tests/test_all.cpp -o test_all
./test_all
```

```bat
cl /nologo /utf-8 /std:c++20 /EHsc /W4 /Iinclude tests\test_all.cpp /Fe:test_all.exe
test_all.exe
```

测试覆盖所有已映射的中文词汇。当前在 GCC 15.2（MSYS2 UCRT64）与 MSVC 14.44（Visual Studio 2022）的 C++20 模式下通过。

## 贡献

1. 修改或新增映射：在 `include/cppzh/` 对应的头文件中，先包含原始标准头，再包含 `core`（以及需要的依赖模块），最后写 `#define 中文 英文`。
2. 新增模块时同步更新 [tests/test_all.cpp](tests/test_all.cpp) 与本 README 的模块列表。
3. 保持每个头文件可单独编译；运行上面的测试后提交 Pull Request。

## 许可证

本项目基于 [MIT License](LICENSE) 开源。