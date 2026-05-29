# 图书借阅管理系统（C）

一个基于控制台的图书借阅管理系统，支持管理员与读者两种角色，覆盖图书/读者信息管理、借阅与归还流程及查询功能。

## 功能概览

- 管理员：图书信息管理、读者信息管理、书籍查询、借阅/还书信息查询
- 读者：注册、图书查询、借书、还书、修改密码
- 菜单式交互，适合作为 C 语言课程设计或练习项目

## 构建与运行

```bash
make
./library_management
```

或直接使用 gcc：

```bash
gcc -Wall -Wextra -std=c11 -o library_management src/library_management.c
./library_management
```

## 默认登录信息

- 管理员密码：`admin`

## 说明

- 数据仅保存在内存中，程序退出后不会持久化。
- 默认最大借阅数量为 1 本、最长借阅天数为 15 天（可在源码中修改宏定义）。

## 目录结构

```
.
├── src/
│   └── library_management.c
└── README.md
```

## 许可

MIT License
