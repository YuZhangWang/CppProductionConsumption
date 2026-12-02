# 生产者消费者问题 · CppProductionConsumption

![Language](https://img.shields.io/badge/Language-C%2B%2B-2563eb)
![Archive](https://img.shields.io/badge/Archive-Coursework-0f766e)
![Status](https://img.shields.io/badge/Status-Verified-16a34a)

> 生产者消费者问题记录了 YuZhangWang 在 C++学习笔记 中的一次真实编程实践，当前版本围绕代码实践补全了构建、运行、边界和来源说明。

## 项目简介

这是 YuZhangWang 在**没有使用生成式 AI 辅助写代码的年代**完成并保存下来的独立课程项目。原始代码记录了课程训练中的问题拆解、数据结构和程序设计过程；当前仓库在此基础上完成了可读性整理、构建入口补全、敏感信息清理和运行文档补齐。

项目所在学习分类为 **C++学习笔记**。本仓库只发布当前目录中能够确认属于个人作业的源码，不包含第三方 clone、聚合仓库缓存、IDE 构建产物或数据库运行目录。

## 项目亮点

- 保留原始问题意图，同时以当前的工程标准补充入口、依赖和验证说明。
- 代码规模为 **1 个源码/配置文件、约 118 行有效代码**，适合直接阅读和二次练习。
- 核心主题是 **代码实践**，涉及 程序设计 中的 输入、状态、处理步骤和输出之间的关系。
- 个人作者水印已覆盖 **1 个文本文件**；新增的 README、构建文件和忽略规则不计入原始水印统计。
- 已加入可独立使用的 `.gitignore` 和构建说明，避免把本地 IDE、缓存、资源和二进制产物一起提交。

## 技术栈

| 项目项 | 内容 |
| --- | --- |
| 分类 | C++学习笔记 |
| 主要语言 | C++ |
| 源码规模 | 118 行 |
| 原始目录 | `C&C++/70ProductionConsumption` |
| 早期聚合仓库 | [`C-CPP-Demo`](https://github.com/YuZhangWang/C-CPP-Demo) |
| 独立仓库 | [`CppProductionConsumption`](https://github.com/YuZhangWang/CppProductionConsumption) |
| 配套博客 | [生产者消费者问题](https://yuzhang.wang/project-cpp-production-consumption/) |

## 目录结构

```text
.gitignore
CMakeLists.txt
ConsoleUtf8.h
ProductionConsumption.cpp
```

主要入口：

- 请查看项目目录

## 快速开始

```powershell
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

编译后按照 `CMakeLists.txt` 中声明的目标名运行可执行文件。若使用单文件直接编译，也可从项目根目录执行：

```powershell
g++ -std=c++14 -O2 Main.cpp -o Main.exe
```

## 核心设计

该项目的关键不变量是：**所有输入都必须在使用前校验，所有失败路径都必须给出明确结果**。

从源码中可以观察到以下结构：

- 函数与流程：`main`、`Run`、`ProducerWorker`、`ConsumerWorker`、`ProduceOne`、`ConsumeOne`、`PrintBufferStateLocked`
- 类与数据模型：`ProducerConsumerSystem`
- 主要复杂度判断：复杂度需要结合实际循环层数与数据结构操作来估计，而不能只看文件名
- 需要重点验证的边界：空输入、正常输入、边界输入、重复输入和非法输入

## 核心代码片段

以下片段来自仓库中的真实实现，仅用于快速理解控制流：

```cpp
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <deque>
#include <iostream>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

namespace
{
constexpr std::size_t BufferCapacity = 10;
constexpr int ProducerCount = 3;
constexpr int ConsumerCount = 1;

class ProducerConsumerSystem
{
public:
    void Run()
    {
        std::vector<std::thread> Workers;
        Workers.reserve(ProducerCount + ConsumerCount);

        for (int ProducerIndex = 0; ProducerIndex < ProducerCount; ++ProducerIndex)
        {
            Workers.emplace_back(&ProducerConsumerSystem::ProducerWorker, this, ProducerIndex + 1);
```

## 正确性与边界

阅读或修改本项目时，建议至少检查以下事项：

| 检查项 | 关注点 |
| --- | --- |
| 正常路径 | 输入满足题目前提时，结果是否与手工计算一致 |
| 空输入 | 空集合、空字符串或没有可处理记录时，是否安全退出 |
| 边界值 | 最小/最大值、重复值和临界资源是否被正确处理 |
| 失败路径 | 非法输入或资源不可用时，是否释放资源并给出明确结果 |
| 历史兼容 | 重构前后的行为和命名是否保持可解释的对应关系 |

由于这是课程项目，函数边界和输入格式仍带有当时的练习语境。README 不把“能够运行”夸大为“可以用于生产”；真实工程还需要更完整的测试、日志、配置管理和安全审查。

## 与线上旧版本的关系

本仓库与早期聚合仓库 `C-CPP-Demo` 中保存的课程代码同源。当前版本重新整理了目录、命名、注释与工程说明，因此没有把旧目录直接复制成新仓库。

当前版本更强调以下差异：

1. 数字前缀和旧式缩写已改成可读的项目与类名；
2. 统一了左大括号换行、作者水印和个人工程约定；
3. 清除了 `.idea`、构建缓存、第三方依赖目录和可能包含凭据的本地配置；
4. 将分散的课程代码按独立项目拆分，使每个仓库都能单独描述和验证。

## 可继续改进

- 增加可重复测试、清晰依赖和输入输出说明。
- 为基础题目补充固定输入输出测试，为交互程序补充状态转换测试。
- 将输入解析、核心算法和展示层继续解耦。
- 增加一份最小样例数据，并说明如何复现文章中的结果。

## 相关文章

- 博客文章：[生产者消费者问题](https://yuzhang.wang/project-cpp-production-consumption/)
- GitHub 仓库：[CppProductionConsumption](https://github.com/YuZhangWang/CppProductionConsumption)
- 项目总览：[YuZhangWang 的项目档案](https://yuzhang.wang/project/)

## 作者

**YuZhangWang**

- 博客：<https://yuzhang.wang/>
- GitHub：<https://github.com/YuZhangWang>

## 使用说明

本项目用于个人学习经历展示与课程知识复盘。仓库中的第三方名称、标准库接口和外部服务仍归各自权利人所有；除非另有说明，本项目不包含第三方项目的完整源码。未经作者书面许可，不应把本项目描述为生产级系统或商业交付。
