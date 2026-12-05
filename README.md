[**简体中文**](README.md) | [English](README.en.md)

# C/C++ Linux 调试实验（Debugging Labs）

面向在 Linux 系统上开发的 C/C++ 工程师的实战调试练习。

本仓库包含一系列**故意埋入 bug** 的程序，用于练习使用真实的 Linux 工具进行调试，例如 GDB、Valgrind、Sanitizer、strace、systemd 和 journalctl。

它面向技术培训、初级开发者辅导，以及调试方法论的实战教学。

## 覆盖的主题

- 段错误（Segmentation fault）
- 非法内存访问（Invalid memory access）
- 释放后使用（Use-after-free）
- 双重释放（Double free）
- 内存泄漏（Memory leak）
- 竞态条件（Race condition）
- 死锁（Deadlock）
- 核心转储（Core dump）
- GDB
- Valgrind
- AddressSanitizer
- ThreadSanitizer
- strace
- systemd 服务故障
- 基于 journalctl 的排查

## 为什么创建这个仓库

很多开发者能写代码，但当程序崩溃、卡死、内存泄漏或行为不稳定时却无从下手。

这些实验教授一套结构化的调试方法：

1. 复现问题
2. 观察症状
3. 收集证据
4. 形成假设
5. 选择合适的工具
6. 验证根因
7. 记录修复

目标不只是修 bug，而是学会如何从症状一步步推理到证据。

## 前置条件

推荐环境：

- Linux
- GCC 或 Clang
- CMake
- GDB
- Valgrind
- strace
- systemd
- journalctl

可选但推荐：

- AddressSanitizer
- ThreadSanitizer

## 现有实验

| 实验 | 主题 | 主要工具 |
|---|---|---|
| 01 | 段错误 | GDB |
| 02 | 内存泄漏 | Valgrind |
| 03 | 释放后使用 | AddressSanitizer |
| 04 | 死锁 | GDB |

## 实验中使用的工具

| 工具 | 主要作用 | 解决的问题 |
|---|---|---|
| CMake | 配置和构建项目 | 把源代码编译成 `buggy` 和 `fixed` |
| GCC/Clang | 编译 C 代码 | 发现编译错误、警告，并生成调试信息 |
| GDB | 运行时调试器 | 查看崩溃位置、调用栈、变量和指针 |
| `coredumpctl` | 查看程序崩溃后的 core dump | 对已经发生的崩溃进行事后分析 |
| Valgrind Memcheck | 动态检查内存 | 查找内存泄漏、非法读写、未初始化内存 |
| CTest | 自动运行测试和 Valgrind | 把内存检查纳入自动化验证 |
| AddressSanitizer | 编译期插入内存检查逻辑 | 检测释放后使用、越界访问等问题 |

可以简单记成：

```text
GDB：程序崩溃了，我想现场调查。
coredumpctl：程序已经崩溃了，我想事后调查。
Valgrind：程序哪里分配了内存却没有释放？
AddressSanitizer：程序哪里访问了不应该访问的内存？
```

## 规划中的实验

| 实验 | 主题 | 主要工具 |
|---|---|---|
| 05 | 文件缺失 / 系统调用错误 | strace |
| 06 | Linux 服务崩溃 | systemd + journalctl |

## 建议的工作流程

每个实验：

1. 编译有 bug 的程序
2. 运行并观察故障
3. 可靠地复现问题
4. 使用建议的工具进行排查
5. 定位根因
6. 修复 bug
7. 写一段简短的调试笔记

调试笔记示例：

```txt
症状（Symptom）：
使用的工具（Tool used）：
发现的证据（Evidence found）：
根因（Root cause）：
修复（Fix）：
经验教训（Lesson learned）：
```

## 仓库结构

```txt
cpp-linux-debugging-labs/
├── labs/
│   ├── 01-segfault-gdb/
│   ├── 02-memory-leak-valgrind/
│   └── 03-use-after-free-asan/
├── LICENSE
├── README.md
└── README.en.md
```

更多实验和文档正在规划中，将逐步补充。

## 商业价值

本仓库可用于：

* C/C++ 培训
* Linux 调试培训
* 初级开发者辅导
* 技术救援准备
* 嵌入式 Linux 可靠性基础

它展示了一套基于复现、证据收集、工具辅助排查和清晰技术文档的实用调试方法。

## 许可证

本项目基于 MIT 许可证发布。

代码与练习仅供教学使用，可在注明出处的前提下复用、修改和改编。
