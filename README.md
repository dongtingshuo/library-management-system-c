# Library Management System in C / 图书借阅管理系统（C）

[![CI](https://github.com/dongtingshuo/library-management-system-c/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/dongtingshuo/library-management-system-c/actions/workflows/ci.yml)
[![Docs](https://github.com/dongtingshuo/library-management-system-c/actions/workflows/docs.yml/badge.svg?branch=main)](https://github.com/dongtingshuo/library-management-system-c/actions/workflows/docs.yml)
[![Language: C11](https://img.shields.io/badge/language-C11-315b4a.svg)](CMakeLists.txt)
[![License: MIT](https://img.shields.io/badge/license-MIT-315b4a.svg)](LICENSE)
[![CMake build](https://img.shields.io/badge/CMake-build-064F8C?logo=cmake&logoColor=white)](CMakeLists.txt)

[![Compilers](https://img.shields.io/badge/Compilers-GCC%20%2F%20Clang-334155?style=flat)](.github/workflows/ci.yml)
[![Tests](https://img.shields.io/badge/Tests-CTest-064F8C?style=flat)](.github/workflows/ci.yml)
[![Sanitizers](https://img.shields.io/badge/Sanitizers-ASan%20%2F%20UBSan-334155?style=flat)](.github/workflows/ci.yml)
![Interface](https://img.shields.io/badge/Interface-CLI-334155?style=flat)
[![Build](https://img.shields.io/badge/Build-Make-334155?style=flat)](Makefile)

English | 中文

## Overview / 项目简介

**EN**: A console-based library borrowing management system written in C. It supports administrator and reader roles, covering book and reader management, listing available books, and borrowing and returning workflows.

**中文**：一个基于控制台的图书借阅管理系统，支持管理员与读者两种角色，覆盖图书/读者信息管理、图书列表、借阅与归还流程。

## Features / 功能概览

- Administrator: list, add, or remove books; list, register, or remove readers; view each reader’s currently borrowed book. / 管理员：查看、新增或删除图书；查看、注册或删除读者；查看读者当前借阅的图书。
- Reader: registration, list books, borrow and return books, and change password. / 读者：注册、查看图书列表、借书、还书、修改密码。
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

- Data is stored in memory only and will be lost after the program exits. The system does not maintain a historical borrowing or return log. / 数据仅保存在内存中，程序退出后不会持久化；不保存历史借阅或还书记录。
- A reader may borrow one book at a time. Returns calculate an overdue fee using the entered elapsed days, with a 15-day grace period and a daily fee of 0.10; these values are defined in source macros. / 每位读者同时只能借 1 本书；归还时根据输入的已借天数计算逾期费用，15 天内不收费，超期每天收取 0.10，相关数值由源码宏定义。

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

[Documentation source / 文档统一来源](docs/DOCUMENTATION_SOURCE.md)
