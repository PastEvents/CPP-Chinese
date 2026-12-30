// 兼容入口测试：验证旧版单头 CPPChinese.h 仍可一次性引入全部汉化模块
// 编译：g++ -std=c++20 -I. tests/legacy_test.cpp -o legacy_test
#include "CPPChinese.h"

正在使用 命名空间 标准;

整型 主函数() {
    向量<整型> 数 = {3, 1, 2};
    排序(数.begin(), 数.end());
    输出 << 数[0] << 结尾换行;
    返回 0;
}
