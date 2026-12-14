# linux-

个人 Linux 学习仓库，用于整理 Linux 基础、C 语言练习、调试工具笔记以及相关代码实现。

## 目录结构

```text
.
├── GDB.md                          # GDB 使用笔记
├── strbuf.c                        # strbuf 实现练习
├── 西邮Linux兴趣小组2024纳新题.md
├── 西邮Linux兴趣小组2025纳新题.md
├── 西邮Linux兴趣小组2026纳新题.md
├── c-primer-plus/                  # 《C Primer Plus》课后题笔记（按章节整理）
├── Strbuf/                         # Strbuf 练习项目（含测试与提交目录）
└── linux_ls/                       # ls 命令的 C 语言实现
    └── 桌面/ls/
        ├── ls.c
        └── makefile
```

## 内容说明

| 目录 / 文件 | 说明 |
| --- | --- |
| `GDB.md` | GDB 调试器使用笔记，包含常用命令与排错方法 |
| `西邮Linux兴趣小组*.md` | 西邮 Linux 兴趣小组 2024–2026 年纳新题整理 |
| `c-primer-plus/` | 《C Primer Plus》各章课后题与学习笔记，详见 [README](c-primer-plus/README.md) |
| `Strbuf/` | Strbuf 任务练习项目，包含 `StrbufTest/` 测试与 `submissions/` 提交目录，详见 [README](Strbuf/README.md) |
| `linux_ls/` | 仿照系统 `ls` 实现的 C 语言程序，支持 `-a`、`-l`、`-i`、`-s`、`-R` 等选项以及多列输出和颜色显示，详见 [README](linux_ls/README.md) |
| `strbuf.c` | 平时练习用的单文件 C 代码 |

> 其中 `c-primer-plus/`、`Strbuf/`、`linux_ls/` 三个目录由各自的独立仓库合并而来，保留了完整的提交历史。

## 编译运行 `linux_ls`

```bash
cd linux_ls/桌面/ls
make
./myls -la
```

## 运行 Strbuf 测试

测试说明见 [Strbuf/StrbufTest/README.md](Strbuf/StrbufTest/README.md)。
