# Contributing / 贡献指南

Keep the public API in `include/library.h`, implementation in `src/library.c`,
and console interaction in `src/main.c`. / 公共 API、实现与控制台交互请分别放在
`include/library.h`、`src/library.c` 与 `src/main.c`。

Behavior changes require unit tests and a sanitizer run:

行为变化必须补充单元测试并运行 sanitizer：

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug -DLIBRARY_ENABLE_SANITIZERS=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```
