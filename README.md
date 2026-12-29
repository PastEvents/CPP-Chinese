# CPP-Chinese

一个整活/学习向的 **C++ 中文宏定义头文件包**，通过 `#define` 将常用的 C++ 关键字、标准库名称和控制流词汇映射为中文，让代码看起来更“中文化”。


## 文件说明

- `CPPChinese.h`：核心汉化头文件
- `LICENSE`：MIT 开源协议
- `README.md`：项目说明

## 快速开始

### 1. 引入头文件

将 `CPPChinese.h` 放到你的代码同目录下，然后：

```cpp
#include <iostream>
#include "CPPChinese.h"
```

### 2. 示例代码

```cpp
#include <iostream>
#include "CPPChinese.h"
正在使用 命名空间 标准;

浮点型 相除(浮点型 a, 浮点型 b) {
    如果 (b == 0) {
        抛 "被除数为0";
    }
    返回 a / b;
}

整型 主函数() {
    尝试{
    	输出 << 除法(1, 1) << 结尾换行;
    }
    捕获 (常量 字符* 异常对象) {
	    输出 << 异常对象 << 结尾换行;
    }
    返回 0;
}
```

等价于普通 C++：

```cpp
#include <iostream>
using namespace std;

double division(double a, double b) {
    if (b == 0) {
        throw "被除数为0";
    }
    return a / b;
}

int main() {
    try {
    	division(1,0);
    }
    catch (const char* e) {
	    cout << e << endl;
    }
    return 0;
}
```

## 使用限制

1. **标点符号仍需使用英文半角**
   - 分号 `;`、括号 `()`、花括号 `{}`、尖括号 `<>` 等语法符号不能直接用中文全角符号替代。
   - 如需映射，可使用类似 `#define 分号 ;` 的方式，但写代码时仍要输入 `分号` 这个词。

2. **预处理指令无法汉化**
   - `#include`、`#define`、`#ifndef` 等必须保持英文。

3. **字符串内部不会被宏替换**
   - 例如 `"被除数为0"` 中的内容属于字符串字面量，不会触发宏展开。

4. **编译器与编码**
   - 源文件需保存为 **UTF-8** 编码。
   - 部分 MSVC 环境可能需要添加 `/utf-8` 编译选项。

5. **异常处理**
   - `throw` 抛出异常后，若没有 `try-catch` 捕获，程序会直接终止。

## 许可证

本项目基于 [MIT License](LICENSE) 开源。
