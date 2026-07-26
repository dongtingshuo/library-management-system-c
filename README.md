# Library Management System in C / 图书借阅管理系统（C）

English | 中文

## Overview / 项目简介

**EN**: A console-based library borrowing management system written in C. It supports administrator and reader roles, covering book management, reader management, borrowing, returning, and query workflows.

**中文**：一个基于控制台的图书借阅管理系统，支持管理员与读者两种角色，覆盖图书/读者信息管理、借阅与归还流程及查询功能。

## Features / 功能概览

- Administrator: book management, reader management, book search, borrowing and return records. / 管理员：图书信息管理、读者信息管理、书籍查询、借阅/还书信息查询。
- Reader: registration, book search, borrow books, return books, and change password. / 读者：注册、图书查询、借书、还书、修改密码。
- Menu-driven console interaction suitable for C coursework or practice. / 菜单式控制台交互，适合作为 C 语言课程设计或练习项目。

## Build & Run / 构建与运行

```bash
make
./library_management
```

Or use CMake with strict warnings and sanitizers / 或使用带严格警告与
sanitizer 的 CMake：

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug -DLIBRARY_ENABLE_SANITIZERS=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/library_management
```

## Default Login / 默认登录信息

- Administrator password / 管理员密码：`admin`

## Notes / 说明

- Data is stored in memory only and will be lost after the program exits. / 数据仅保存在内存中，程序退出后不会持久化。
- The default maximum borrow count is 1 book and the maximum borrowing period is 15 days; both can be changed in source macros. / 默认最大借阅数量为 1 本、最长借阅天数为 15 天，可在源码宏定义中修改。

## Project Structure / 目录结构

```text
.
├── include/
│   └── library.h
├── src/
│   ├── library.c
│   └── main.c
├── tests/
│   └── test_library.c
├── CMakeLists.txt
├── Makefile
└── README.md
```

## License / 许可

MIT License. See [LICENSE](LICENSE). / MIT License，详见 [LICENSE](LICENSE)。

## Contributing and security / 贡献与安全

- [Contributing guide / 贡献指南](CONTRIBUTING.md)
- [Security policy / 安全策略](SECURITY.md)
