# Git Branch & Merge 实践笔记

## 1. 什么是 Git Branch？

Branch（分支）是 Git 中用于隔离开发工作的机制。

每个分支都指向一个提交记录，可以在不同分支上独立开发，避免未完成的功能影响主分支。

## 2. 常见分支类型

| 分支 | 用途 |
|---|---|
| main | 主分支，保存稳定版本 |
| feature | 新功能开发 |
| bugfix | 缺陷修复 |
| hotfix | 紧急问题修复 |

## 3. 常用命令

```bash
# 查看本地分支
git branch

# 创建分支
git branch feature/example

# 切换分支
git switch main

# 创建并切换分支
git switch -c feature/example

# 删除已合并分支
git branch -d feature/example
```

## 4. 什么是 HEAD？

HEAD 是 Git 中指向当前检出位置的引用。

通常情况下，HEAD 指向当前所在的分支。

例如：

```text
HEAD -> feature/git-branch-practice
```

表示当前正在功能分支中工作。

## 5. 什么是 Merge？

Merge（合并）用于将一个分支的修改整合到另一个分支。

例如：

```bash
git switch main
git merge feature/example
```

表示将 feature/example 分支合并到 main 分支。

## 6. 本次实践记录

- 创建功能分支：feature/git-branch-practice
- 在功能分支中创建学习笔记
- 独立提交功能分支的修改
- 将功能分支合并回 main
