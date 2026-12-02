# Git 学习笔记：从入门到分支协作

> 学习仓库：`SmartAsuke/Embedded-Daily-Learning`  
> 本地路径：`D:\Dev\Embedded-Daily-Learning`  
> GitHub：`https://github.com/SmartAsuke/Embedded-Daily-Learning`  
> 当前主分支：`main`  
> 学习进度：第六课完成

---

# 一、Git 与 GitHub 基础

## 1. Git 是什么？

Git 是一个分布式版本控制系统（Distributed Version Control System）。

它主要用于：

- 记录文件和代码的历史变化。
- 比较不同版本之间的差异。
- 回退到之前的版本。
- 创建分支，进行独立开发。
- 与其他开发者协作。

GitHub 是基于 Git 的代码托管和协作平台，可以将本地 Git 仓库托管到远程服务器。

两者的关系：

| 工具 | 作用 |
|---|---|
| Git | 本地版本控制 |
| GitHub | 远程代码托管与协作 |
| Repository | 项目仓库 |
| README.md | 项目说明文档 |
| Commit | 一次版本提交 |
| Branch | 开发分支 |

## 2. Git 环境配置

安装 Git 后，配置提交者身份：

```bash
git --version

git config --global user.name "SmartAsuke"
git config --global user.email "你的GitHub邮箱"

# 查看配置
git config --global --list
```

Git 的用户名和邮箱用于标记提交作者，不等同于 GitHub 登录凭据。

---

# 二、Git 基本工作流程

## 1. Git 的四个核心区域

| 区域 | 英文 | 作用 |
|---|---|---|
| 工作区 | Working Directory | 实际编辑文件的位置 |
| 暂存区 | Staging Area / Index | 选择准备提交的修改 |
| 本地仓库 | Local Repository | 保存已经提交的版本 |
| 远程仓库 | Remote Repository | 托管在 GitHub 等平台上的仓库 |

基本工作流程：

```text
编辑文件
   |
   v
工作区 Working Directory
   |
   | git add
   v
暂存区 Staging Area
   |
   | git commit
   v
本地仓库 Local Repository
   |
   | git push
   v
远程仓库 GitHub
```

需要理解：

- `git add`：将修改加入暂存区。
- `git commit`：在本地仓库创建提交。
- `git push`：将本地提交推送到远程仓库。

## 2. 创建与克隆仓库

克隆远程仓库：

```bash
git clone https://github.com/SmartAsuke/Embedded-Daily-Learning.git

cd Embedded-Daily-Learning
```

查看远程仓库：

```bash
git remote -v
```

默认远程仓库通常叫作 `origin`。

## 3. Git 基础命令

```bash
# 查看当前状态
git status

# 查看工作区修改
git diff

# 添加文件到暂存区
git add README.md

# 查看暂存区修改
git diff --cached

# 创建提交
git commit -m "docs: update README"

# 查看提交历史
git log --oneline

# 推送到远程仓库
git push
```

## 4. Commit 提交规范

建议使用简洁、明确的提交信息。

常见提交前缀：

| 前缀 | 用途 |
|---|---|
| feat | 新增功能 |
| fix | 修复问题 |
| docs | 文档修改 |
| refactor | 代码重构 |
| test | 测试相关 |
| chore | 构建、配置或杂项 |

例如：

```bash
git commit -m "feat: add UART driver"
git commit -m "fix: resolve RC522 SPI issue"
git commit -m "docs: update learning notes"
```

---

# 三、仓库结构与 .gitignore

## 1. .gitignore 的作用

`.gitignore` 用于告诉 Git 哪些尚未被跟踪的文件或目录不需要纳入版本控制。

嵌入式项目中，通常需要忽略编译生成文件、IDE 临时文件和操作系统文件。

示例：

```gitignore
# Compiled files
*.o
*.obj
*.exe
*.axf
*.elf
*.hex
*.bin
*.map
*.lst

# Keil generated directories
Objects/
Listings/

# Temporary files
*.bak
*.tmp

# OS files
.DS_Store
Thumbs.db
desktop.ini
```

验证忽略规则：

```bash
git check-ignore -v Objects/test.o
```

实际验证结果：

```text
.gitignore:22:Objects/  Objects/test.o
```

说明 `Objects/` 规则匹配成功。

注意：

`.gitignore` 不会自动取消已经被 Git 跟踪的文件。

## 2. 当前仓库结构

```text
Embedded-Daily-Learning/
│
├── .gitignore
├── README.md
│
├── C/
│   ├── README.md
│   ├── DataStructures/
│   └── Pointer/
│
├── STM32/
│   └── README.md
│
├── Linux/
│   └── README.md
│
├── Daily-Log/
│   └── README.md
│
└── docs/
    ├── README.md
    ├── Git-Learning-Notes.md
    ├── Git-Branch-Practice.md
    ├── Main-Branch-Update.md
    ├── Feature-Branch-Update.md
    └── Merge-Conflict-Practice.md
```

---

# 四、Git 分支管理（Branch）

## 1. 什么是分支？

Branch 是 Git 中用于隔离开发工作的机制。

每个分支都指向一个提交记录，可以在不同分支上独立开发，避免未完成的修改影响主分支。

常见分支：

| 分支 | 用途 |
|---|---|
| main | 主分支，保存稳定版本 |
| feature | 新功能开发 |
| bugfix | 缺陷修复 |
| hotfix | 紧急问题修复 |

例如，在 STM32 项目中可以这样组织：

```text
main
 |
 +-- feature/rc522-driver
 |
 +-- feature/flashdb-storage
 |
 +-- feature/audio-intercom
 |
 +-- bugfix/uart-communication
```

## 2. HEAD 是什么？

HEAD 是 Git 中指向当前检出位置的引用。

通常情况下，HEAD 指向当前所在的分支。

例如：

```text
HEAD -> feature/rc522-driver
```

表示当前正在 `feature/rc522-driver` 分支中工作。

## 3. 常用分支命令

```bash
# 查看本地分支
git branch

# 查看当前分支
git branch --show-current

# 创建分支
git branch feature/example

# 切换分支
git switch main

# 创建并切换分支
git switch -c feature/example

# 删除已经合并的本地分支
git branch -d feature/example

# 查看已经合并到当前分支的分支
git branch --merged
```

注意：

- `git switch` 只负责切换本地分支。
- `git pull` 用于获取并整合远程更新。
- `git branch -d` 用于删除已经合并的分支。
- 删除分支不会删除已经合并到其他分支的提交历史。

---

# 五、Git 分支合并（Merge）

## 1. 什么是 Merge？

Merge 用于将一个分支的开发成果整合到另一个分支。

例如：

```bash
# 切换到目标分支
git switch main

# 合并功能分支
git merge feature/example
```

需要特别注意：

`git merge` 默认将指定分支合并到当前所在的分支。

因此执行合并前，需要先确认当前所在分支。

## 2. Fast-forward（快进合并）

Fast-forward 是一种不需要创建新合并提交的合并方式。

适用情况：

目标分支没有产生独立的新提交，而待合并分支是目标分支提交历史的直接后继。

示意：

```text
合并前：

main
 |
 A
 |
 B
 |
 C  <- feature


合并后：

main
 |
 A
 |
 B
 |
 C  <- feature
       ^
       |
      main
```

Git 只需要移动 `main` 的分支指针，不需要创建新的 Merge Commit。

本次练习中执行：

```bash
git switch main

git merge feature/git-branch-practice
```

实际结果：

```text
Updating 49892d8..30fbca2
Fast-forward
```

说明快进合并成功。

## 3. Three-way Merge（三方合并）

当两个分支在共同祖先之后分别产生了新的提交时，Git 需要使用三方合并。

三方指的是：

| 版本 | 含义 |
|---|---|
| Base | 两个分支最近的共同祖先 |
| Ours | 当前分支的版本 |
| Theirs | 待合并分支的版本 |

示意：

```text
                  M（main）
                 /
共同祖先 --------
                 \
                  F（feature）
```

Git 比较两个分支相对于共同祖先的修改，再尝试整合。

如果合并成功，通常会创建一个新的 Merge Commit。

本次练习中：

```bash
git switch main

git merge feature/git-branch-practice
```

实际生成：

```text
156e680 Merge branch 'feature/git-branch-practice'
```

对应两个父提交：

- `02bde98`：main 分支的独立提交。
- `7639088`：feature 分支的独立提交。

## 4. 查看分支提交图

```bash
git log --oneline --decorate --graph --all
```

这条命令非常适合观察分支分叉、合并以及提交历史。

---

# 六、Merge Conflict（合并冲突）

## 1. 什么是合并冲突？

当两个分支对同一文件的相同位置进行了不同修改，Git 无法自动判断应该保留哪种修改，就可能产生合并冲突。

例如，共同祖先中有：

```text
SystemMode = BASELINE
```

main 分支修改为：

```text
SystemMode = MAIN
```

feature 分支修改为：

```text
SystemMode = FEATURE
```

Git 无法判断哪个版本符合业务要求，因此需要开发者手动处理。

## 2. 冲突标记

发生冲突时，Git 会在文件中插入标记：

```text
<<<<<<< HEAD
SystemMode = MAIN
=======
SystemMode = FEATURE
>>>>>>> feature/merge-conflict-practice
```

含义：

| 标记 | 含义 |
|---|---|
| `<<<<<<< HEAD` | 当前分支的修改 |
| `=======` | 两边修改的分隔符 |
| `>>>>>>> branch` | 正在合并的分支的修改 |

注意：

这些冲突标记不是正常的代码内容，解决冲突时需要全部清除。

## 3. 冲突解决流程

```text
执行 git merge
       |
       v
Git 检测到冲突
       |
       v
打开冲突文件
       |
       v
分析双方修改
       |
       v
决定保留或组合哪些内容
       |
       v
删除冲突标记并保存文件
       |
       v
git add
       |
       v
git commit
       |
       v
合并完成
```

常用命令：

```bash
# 查看冲突状态
git status

# 查看冲突差异
git diff

# 手动编辑冲突文件后，标记冲突已解决
git add docs/Merge-Conflict-Practice.md

# 检查暂存区
git diff --cached

# 创建合并提交
git commit -m "merge: resolve conflict"
```

也可以使用：

```bash
git merge --abort
```

放弃正在进行的合并，恢复到合并前状态。

## 4. 一个重要细节：git diff --cached 没有输出

本次练习中，我们选择保留：

```text
SystemMode = MAIN
```

这与当前 `main` 分支原本的内容一致。

所以执行：

```bash
git diff --cached
```

时没有输出。

原因是该命令比较暂存区与当前 HEAD，而解决后的文件内容和当前分支原来的内容相同。

但是：

```text
All conflicts fixed but you are still merging.
```

说明合并仍处于进行中。

执行 `git commit` 后，Git 仍然会创建一个拥有两个父提交的 Merge Commit。

这说明：

**文件内容没有变化，不代表 Git 合并历史没有变化。**

---

# 七、GitHub 同步与分支清理

## 1. 推送本地提交

```bash
git push origin main
```

将本地 main 的提交同步到 GitHub。

## 2. 查看本地分支

```bash
git branch
```

## 3. 查看已合并分支

```bash
git branch --merged
```

## 4. 删除已经合并的功能分支

```bash
git branch -d feature/example
```

本次实践中，成功删除：

```bash
git branch -d feature/git-branch-practice

git branch -d feature/merge-conflict-practice
```

最后只保留：

```text
* main
```

## 5. 验证本地和远程是否同步

```bash
git status
```

理想结果：

```text
On branch main
Your branch is up to date with 'origin/main'.

nothing to commit, working tree clean
```

---

# 八、Git 命令速查表

| 命令 | 用途 |
|---|---|
| `git --version` | 查看 Git 版本 |
| `git config --global --list` | 查看全局配置 |
| `git clone` | 克隆仓库 |
| `git remote -v` | 查看远程仓库 |
| `git status` | 查看工作区状态 |
| `git diff` | 查看未暂存修改 |
| `git diff --cached` | 查看暂存区修改 |
| `git add` | 添加修改到暂存区 |
| `git commit` | 创建提交 |
| `git log --oneline` | 查看提交历史 |
| `git push` | 推送到远程仓库 |
| `git pull` | 获取并整合远程更新 |
| `git check-ignore -v` | 检查忽略规则 |
| `git branch` | 查看本地分支 |
| `git switch` | 切换分支 |
| `git switch -c` | 创建并切换分支 |
| `git branch -d` | 删除已合并分支 |
| `git branch --merged` | 查看已合并分支 |
| `git merge` | 合并分支 |
| `git merge --abort` | 取消正在进行的合并 |
| `git log --graph --all` | 查看分支提交图 |
| `git show --no-patch --pretty=raw HEAD` | 查看提交及其父提交 |

---

# 九、当前学习成果与 Git 提交记录

## 1. 已完成课程

| 课程 | 学习内容 | 状态 |
|---|---|---|
| 第一课 | Git 与 GitHub 入门 | 完成 |
| 第二课 | Git 环境配置 | 完成 |
| 第三课 | 克隆远程仓库 | 完成 |
| 第四课 | Git 基本工作流程 | 完成 |
| 第五课 | 仓库结构与 .gitignore | 完成 |
| 第六课 | 分支、合并与冲突解决 | 完成 |

## 2. 第六课关键提交

```text
503c43c merge: resolve system mode conflict
8661547 docs: update system mode on feature branch
5265818 docs: update system mode on main branch
e6d1a3e docs: add merge conflict practice baseline
156e680 Merge branch 'feature/git-branch-practice'
30fbca2 docs: add branch and merge practice notes
```

## 3. 当前仓库状态

- 当前分支：`main`
- 本地功能分支：已清理
- 远程同步：已完成
- 工作区：干净
- 最新提交：`503c43c`

---

# 十、下一阶段学习路线

Git 基础与分支协作已经完成，下一步进入版本回退与撤销操作。

| 课程 | 学习主题 | 主要命令 |
|---|---|---|
| 第七课 | 版本回退与修改撤销 | `reset`、`revert`、`restore` |
| 第八课 | Git 冲突进阶 | 冲突分析与协作处理 |
| 第九课 | GitHub 协作开发 | Fork、Pull Request、Issue |
| 第十课 | GitHub Actions | CI、自动化工作流 |
| 第十一课 | Git 工作流实践 | 功能分支、提交规范、版本管理 |

最终目标：

能够独立使用 Git 管理个人项目，理解团队开发中的分支协作流程，并将 Git 熟练应用于 STM32、Linux、Qt 等软件开发项目。
