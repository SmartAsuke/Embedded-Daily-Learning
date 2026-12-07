# GitHub-Network-Troubleshooting

> GitHub HTTPS 连接异常排查记录
>
> 故障类型：Git Push 失败、HTTPS 连接重置、TLS 握手异常  
> 开发环境：Windows 11 / PowerShell 7 / Git for Windows  
> 网络环境：Clash 本地代理  
> 解决方案：Git HTTPS 代理 + OpenSSL TLS 后端

---

## 1. 故障现象

在向 GitHub 远程仓库推送本地提交时，连续执行 `git push` 均失败。

远程仓库：

```text
https://github.com/SmartAsuke/Embedded-Daily-Learning.git
```

### 1.1 初始错误

第一次执行：

```powershell
git push
```

返回：

```text
fatal: unable to access 'https://github.com/SmartAsuke/Embedded-Daily-Learning.git/':
Failed to connect to github.com port 443 after 21147 ms:
Could not connect to server
```

再次执行：

```text
fatal: unable to access 'https://github.com/SmartAsuke/Embedded-Daily-Learning.git/':
Recv failure: Connection was reset
```

### 1.2 初步判断

故障并不一定意味着 GitHub 服务不可用。

可能涉及以下问题：

- 本机网络无法正常访问 GitHub。
- 网络策略或代理规则重置了 HTTPS 连接。
- Git 未正确使用本机代理。
- TLS 后端与当前 Windows 环境存在兼容性问题。
- Git Credential Manager 无法正常获取身份凭据。

因此，需要从网络连接、TLS 通信和身份认证三个层面逐步排查。

---

## 2. 第一阶段：检查 DNS 和网络连通性

### 2.1 使用 ping 检查域名解析

执行：

```powershell
ping github.com
```

返回示例：

```text
正在 Ping github.com [57.155.223.240]
来自 57.155.223.240 的回复:
字节=32 时间=87ms TTL=107
```

结果：Ping 成功，丢包率为 0%。

说明：

- 域名能够解析为 IP 地址。
- 本机能够通过 ICMP 与目标地址通信。

注意：Ping 成功不代表 HTTPS 服务一定可以正常访问。

### 2.2 检查 TCP 443 端口

HTTPS 默认使用 TCP 443 端口。

执行：

```powershell
Test-NetConnection github.com -Port 443
```

关键输出：

```text
ComputerName     : github.com
RemoteAddress    : 57.155.223.240
RemotePort       : 443
TcpTestSucceeded : True
```

结果：TCP 443 连接成功。

说明本机能够与目标地址建立 TCP 连接。

但这还不能证明 TLS 握手和 HTTP 请求一定正常。

---

## 3. 第二阶段：检查 Git 代理配置

### 3.1 检查 Git 全局代理

执行：

```powershell
git config --show-origin --get-regexp "http.*proxy"
```

如果没有输出，说明没有匹配到相关 Git HTTP 代理配置。

### 3.2 检查系统代理环境变量

执行：

```powershell
Get-ChildItem Env: | Where-Object {
    $_.Name -match 'proxy'
}
```

如果没有输出，说明当前进程环境中没有匹配的代理环境变量。

注意：

Git 配置、环境变量和 Windows 系统代理是不同的配置来源，不能简单认为其中一个为空就代表其他代理设置也不存在。

### 3.3 确认 Clash 本地代理端口

本次环境中，Clash HTTP 代理监听地址为：

```text
127.0.0.1:7897
```

其中：

- `127.0.0.1`：本机回环地址。
- `7897`：Clash 配置的 HTTP 代理端口。

可使用以下命令检查端口：

```powershell
Test-NetConnection 127.0.0.1 -Port 7897
```

如果 `TcpTestSucceeded` 为 `True`，说明本机可以连接该代理端口。

---

## 4. 第三阶段：检查 HTTPS 和 TLS 通信

### 4.1 使用 curl 检查 HTTPS

执行：

```powershell
curl.exe -Iv --max-time 15 https://github.com
```

关键输出：

```text
* Host github.com:443 was resolved.
* Trying 20.205.243.166:443...
* schannel: disabled automatic use of client certificate
* ALPN: curl offers http/1.1
* ALPN: server accepted http/1.1
* Established connection to github.com
* using HTTP/1.x
> HEAD / HTTP/1.1
> Host: github.com
> Request completely sent off
```

说明：

1. DNS 解析成功。
2. TCP 连接成功。
3. TLS 握手成功。
4. HTTP 请求已经发送。

但是，此次输出没有看到服务器返回 HTTP 响应头。

因此，不能仅凭 TCP 连接成功就认定整个 HTTPS 请求正常。

### 4.2 理解 HTTPS 通信过程

```text
应用层：HTTP
       |
       | HEAD / HTTP/1.1
       v
传输层：TCP
       |
       | 建立连接
       v
安全层：TLS
       |
       | 加密、身份验证
       v
网络层：IP
       |
       v
目标服务器
```

Git 使用 HTTPS 时，需要依赖底层网络连接和 TLS 通信。

只要其中某个环节异常，就可能导致 Git Push 失败。

---

## 5. 第四阶段：分析真正的故障原因

经过进一步排查，确认存在两个主要问题。

### 5.1 问题一：Git 直连 GitHub 被网络策略重置

原始 Git 配置没有设置 HTTP 代理。

因此：

```powershell
git push
```

会尝试直接连接 GitHub：

```text
Git
 |
 v
github.com:443
 |
 v
网络连接被重置或超时
```

虽然部分网络测试可以成功，但实际 Git HTTPS 通信仍然可能被网络策略干扰。

解决方案：让 Git 通过本机 Clash 代理访问 GitHub。

### 5.2 问题二：Schannel TLS 后端异常

在配置代理后，Git 仍然出现 TLS 错误：

```text
SEC_E_NO_CREDENTIALS
```

这表明 Windows Schannel TLS 后端在当前环境下无法正常完成所需的安全凭据处理。

Git for Windows 支持不同的 TLS 后端。

**Schannel**

- Windows 原生安全通信接口。
- 使用 Windows 提供的证书和安全机制。
- 与 Windows 安全组件集成。

**OpenSSL**

- 独立的 TLS/SSL 实现。
- 使用自身的 TLS 协议实现和证书验证机制。
- 不依赖 Schannel 完成 TLS 通信。

解决方案：将 Git HTTPS TLS 后端切换为 OpenSSL。

```powershell
git config --global http.sslBackend openssl
```

注意：切换 TLS 后端不等于关闭证书验证，不应该通过关闭 SSL 证书验证来解决此类问题。

### 5.3 问题三：Git Credential Manager 身份认证异常

另外，Git Credential Manager 在受限会话中无法正常获取 Windows 凭据。

需要区分：

- 网络连接：能否连接 GitHub。
- TLS 通信：能否建立安全连接。
- 身份认证：能否证明当前用户拥有访问仓库的权限。

本次通过已经登录的 GitHub 网页完成相关提交操作，再通过代理拉取并同步本地分支。

因此，不能把身份认证异常与前面的网络连接异常混为一谈。

---

## 6. 最终解决方案

### 6.1 配置 Git 全局 HTTP 代理

执行：

```powershell
git config --global http.proxy http://127.0.0.1:7897
```

作用：

让 Git 的 HTTP/HTTPS 请求通过本机 Clash HTTP 代理转发。

### 6.2 切换 TLS 后端

执行：

```powershell
git config --global http.sslBackend openssl
```

作用：

让 Git 使用 OpenSSL 处理 HTTPS TLS 通信，而不是使用原来的 Schannel 后端。

### 6.3 检查配置

执行：

```powershell
git config --global --get http.proxy
git config --global --get http.sslBackend
```

预期输出：

```text
http://127.0.0.1:7897
openssl
```

### 6.4 验证远程仓库通信

先执行：

```powershell
git ls-remote origin
```

正常情况下，可以看到远程仓库的引用信息：

```text
<commit-hash>    HEAD
<commit-hash>    refs/heads/main
```

再执行：

```powershell
git push
```

成功后，Git 会输出类似：

```text
Enumerating objects: ...
Counting objects: ...
Writing objects: ...
To https://github.com/...
   <old>..<new>  main -> main
```

至此，Git HTTPS 通信恢复正常。

---

## 7. 常用排障命令速查

| 排查目标 | 命令 |
|---|---|
| 检查 DNS 和 ICMP | `ping github.com` |
| 检查 TCP 443 | `Test-NetConnection github.com -Port 443` |
| 检查代理端口 | `Test-NetConnection 127.0.0.1 -Port 7897` |
| 检查 Git 代理 | `git config --show-origin --get-regexp "http.*proxy"` |
| 检查环境代理 | `Get-ChildItem Env: \| Where-Object { $_.Name -match 'proxy' }` |
| 检查 HTTPS | `curl.exe -Iv --max-time 15 https://github.com` |
| 检查远程仓库 | `git ls-remote origin` |
| 检查远程地址 | `git remote -v` |
| 检查 Git 配置 | `git config --global --list --show-origin` |
| 检查工作区 | `git status` |

---

## 8. 延伸知识

### 8.1 Git 的网络通信不等于 Git 本身

Git 是版本控制工具，但 Git 的远程操作依赖网络通信。

执行：

```powershell
git push
```

背后涉及：

1. Git 读取本地提交和远程引用。
2. 建立远程连接。
3. 通过 HTTP 或 SSH 协议进行通信。
4. 完成必要的身份认证。
5. 传输 Git 对象和引用更新。
6. 更新远程分支。

因此，排查 Git Push 失败时，应该区分 Git 操作本身的问题和底层网络通信问题。

### 8.2 HTTP 代理与 SOCKS5 代理

常见代理协议：

| 类型 | 示例 |
|---|---|
| HTTP | `http://127.0.0.1:7897` |
| SOCKS5 | `socks5://127.0.0.1:7897` |
| SOCKS5（远程 DNS） | `socks5h://127.0.0.1:7897` |

具体使用哪一种，需要与代理客户端实际监听的协议和端口一致。

### 8.3 全局配置与仓库局部配置

Git 配置存在不同作用范围：

```text
系统配置：--system
全局配置：--global
仓库配置：--local
```

例如：

```powershell
git config --global http.proxy http://127.0.0.1:7897
```

表示对当前 Windows 用户的所有 Git 仓库生效。

如果只想让某个仓库使用代理，可以进入仓库目录后执行：

```powershell
git config --local http.proxy http://127.0.0.1:7897
```

### 8.4 如何恢复默认配置

如果以后不再需要代理：

```powershell
git config --global --unset http.proxy
```

如果想恢复 Git 默认 TLS 后端选择：

```powershell
git config --global --unset http.sslBackend
```

注意：取消配置后，Git 会重新使用默认行为。如果网络仍然需要代理，GitHub HTTPS 通信可能再次失败。

---

## 9. 故障总结

本次 GitHub Push 故障并不是单一问题，而是网络代理、TLS 后端和身份认证问题叠加导致的。

最终解决方案：

```powershell
git config --global http.proxy http://127.0.0.1:7897
git config --global http.sslBackend openssl
```

本次排障掌握的核心知识：

- DNS 解析与 IP 地址。
- TCP 连接与 443 端口。
- HTTPS 和 TLS 握手。
- HTTP 代理与本地代理端口。
- Windows Schannel 与 OpenSSL。
- Git Credential Manager 身份认证。
- Git 全局配置与仓库局部配置。

**核心经验：遇到 Git Push 失败，不要立即怀疑 Git 操作本身。应该从 DNS、TCP、TLS、HTTP、身份认证逐层排查，定位真正出现问题的环节。**

---

> 学习记录：Embedded-Daily-Learning  
> 分类：Git / 网络通信 / 故障排查  
> 标签：GitHub、HTTPS、Clash、TLS、OpenSSL、Schannel、Git Proxy