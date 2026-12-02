# Git 学习阶段总结：从零开始使用 Git 与 GitHub

> 学习仓库：`SmartAsuke/Embedded-Daily-Learning`  
> 本地路径：`D:\Dev\Embedded-Daily-Learning`  
> 默认分支：`main`  
> 当前进度：Git 入门阶段五课全部完成

---

## 一、课程完成情况

| 课程 | 学习主题 | 核心成果 |
|---|---|---|
| 第一课 | Git 与 GitHub 入门 | 创建 GitHub 仓库，认识 Git 的基本用途 |
| 第二课 | Git 环境配置 | 安装 Git，配置用户名和邮箱 |
| 第三课 | 克隆远程仓库 | 创建本地开发目录，使用 `git clone` |
| 第四课 | Git 基本工作流程 | 理解工作区、暂存区、本地仓库和远程仓库 |
| 第五课 | 仓库结构与 `.gitignore` | 建立分类目录，配置忽略规则，完成提交与推送 |

## 二、逐课知识回顾

### 第一课：Git 与 GitHub 入门

**学习目标：** 理解版本控制的意义，建立自己的 GitHub 学习仓库。

主要知识：

- Git：分布式版本控制系统。
- GitHub：基于 Git 的代码托管与协作平台。
- Repository：代码仓库。
- README.md：仓库说明文档。
- Public / Private：公开仓库与私有仓库。

实战成果：

- 创建 GitHub 账号并建立仓库。
- 创建 `Embedded-Daily-Learning` 仓库。
- 初始化 README.md。

### 第二课：Git 环境配置

**学习目标：** 安装 Git，并配置本机提交身份。

主要知识：

- Git 是本地运行的版本控制工具。
- Git 用户名和邮箱用于标记提交作者。
- Git 全局配置适用于当前用户的所有仓库。

常用命令：

```bash
git --version

git config --global user.name "用户名"
git config --global user.email "GitHub邮箱"

git config --global --list
```

注意：Git 配置的用户名和邮箱是提交元数据，并不等同于 GitHub 登录凭据。

### 第三课：克隆远程仓库

**学习目标：** 将 GitHub 仓库下载到本地，建立本地与远程仓库的连接。

本地项目路径：

```text
D:\Dev\Embedded-Daily-Learning
```

核心命令：

```bash
git clone https://github.com/SmartAsuke/Embedded-Daily-Learning.git

cd Embedded-Daily-Learning

git remote -v

git status
```

主要概念：

- `clone`：克隆远程仓库。
- `.git`：Git 仓库的内部管理目录。
- `origin`：默认远程仓库名称。
- `remote`：管理远程仓库连接。

理解本地仓库与远程仓库之间的关系：

```text
本地电脑                         GitHub
┌──────────────────┐           ┌──────────────────┐
│ Embedded-Daily...│           │ Embedded-Daily...│
│                  │           │                  │
│ 工作区            │           │ 远程仓库          │
│ 暂存区            │  <------> │                  │
│ 本地仓库          │           │                  │
└──────────────────┘           └──────────────────┘
```

### 第四课：Git 基本工作流程

**学习目标：** 掌握从修改文件到提交版本的完整流程。

重点理解 Git 的四个区域：

| 区域 | 英文 | 作用 |
|---|---|---|
| 工作区 | Working Directory | 实际编辑文件的地方 |
| 暂存区 | Staging Area | 选择准备提交的修改 |
| 本地仓库 | Local Repository | 保存已经提交的版本 |
| 远程仓库 | Remote Repository | 托管在 GitHub 等平台上的仓库 |

核心工作流程：

```text
修改文件
   │
   ▼
工作区 Working Directory
   │
   │ git add
   ▼
暂存区 Staging Area
   │
   │ git commit
   ▼
本地仓库 Local Repository
   │
   │ git push
   ▼
远程仓库 GitHub
```

核心命令：

```bash
# 查看工作区状态
git status

# 查看尚未暂存的修改
git diff

# 添加文件到暂存区
git add README.md

# 查看暂存区中的修改
git diff --cached

# 提交版本
git commit -m "docs: update README"

# 查看提交历史
git log --oneline

# 推送到 GitHub
git push
```

理解三个关键命令：

- `git add`：选择需要提交的修改。
- `git commit`：在本地仓库创建一个版本记录。
- `git push`：将本地提交推送到远程仓库。

### 第五课：仓库结构与 .gitignore

**学习目标：** 建立适合长期学习和嵌入式开发的仓库结构，避免提交不必要的文件。

完成的工作：

1. 创建 `.gitignore`。
2. 创建 C、STM32、Linux、Daily-Log、docs 等分类目录。
3. 为分类目录创建 README.md。
4. 更新仓库根目录 README.md。
5. 验证忽略规则。
6. 完成 Commit。
7. 完成 Push。

当前仓库结构：

```text
Embedded-Daily-Learning/
│
├── .gitignore
├── README.md
│
├── C/
│   ├── README.md
│   ├── Pointer/
│   └── DataStructures/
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
    └── README.md
```

`.gitignore` 的作用：

告诉 Git 哪些尚未被跟踪的文件或目录不需要纳入版本控制。

常见忽略规则：

```gitignore
# 编译生成文件
*.o
*.obj
*.exe
*.elf
*.hex
*.bin
*.axf

# Keil 生成目录
Objects/
Listings/

# 临时文件
*.bak
*.tmp

# 系统文件
.DS_Store
Thumbs.db
desktop.ini
```

验证规则：

```bash
git check-ignore -v Objects/test.o
```

你的实际输出：

```text
.gitignore:22:Objects/  Objects/test.o
```

说明 Git 成功匹配了 `Objects/` 忽略规则。

注意：`.gitignore` 不会自动取消已经被 Git 跟踪的文件。

---

## 三、目前掌握的 Git 命令

| 命令 | 用途 |
|---|---|
| `git --version` | 查看 Git 版本 |
| `git config` | 配置 Git |
| `git clone` | 克隆远程仓库 |
| `git remote -v` | 查看远程仓库 |
| `git status` | 查看当前状态 |
| `git add` | 添加修改到暂存区 |
| `git diff` | 查看工作区修改 |
| `git diff --cached` | 查看暂存区修改 |
| `git commit` | 创建本地提交 |
| `git log --oneline` | 查看提交历史 |
| `git push` | 推送到远程仓库 |
| `git check-ignore -v` | 检查忽略规则 |

## 四、已经完成的实际成果

### GitHub 仓库

`https://github.com/SmartAsuke/Embedded-Daily-Learning`

### 本地开发环境

`D:\Dev\Embedded-Daily-Learning`

### 已完成的重要提交

第五课提交记录：

```text
77a1743 chore: organize repository structure
```

推送结果：

```text
bf41fe5..77a1743  main -> main
```

说明本地提交已经成功同步到 GitHub。

## 五、现阶段应该形成的知识体系

现在需要真正记住的不是某几个命令，而是以下几个概念：

1. Git 管理的是文件的版本变化，而不只是上传文件。
2. `git add` 是选择修改，`git commit` 是保存版本。
3. 本地提交与 GitHub 远程同步是两个不同的过程。
4. `.gitignore` 用来管理不需要纳入版本控制的文件。
5. 合理的仓库结构可以帮助长期维护项目。

---

## 六、下一阶段学习路线

接下来从基础版本控制进入实际开发协作。

| 阶段 | 学习主题 | 关键知识 |
|---|---|---|
| 第六课 | 分支与合并 | branch、switch、merge |
| 第七课 | 版本回退与撤销 | reset、revert、restore |
| 第八课 | 冲突解决 | Merge Conflict |
| 第九课 | GitHub 协作 | Fork、Pull Request、Issue |
| 第十课 | GitHub Actions | CI、自动化工作流 |
| 第十一课 | Git 工作流实践 | 功能分支、提交规范、版本管理 |

最终目标：

能够独立管理个人项目，理解团队协作中的 Git 工作流程，并将 Git 熟练应用到 STM32、Linux、Qt 等开发项目中。
