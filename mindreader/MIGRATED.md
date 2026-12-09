# 归档说明

本目录原本位于 OrbDuel 仓库的 `legacy-mindreader/`（从未被追踪），
2026-12-10 迁入本仓库（FYP）的 `mindreader/` 子目录，作为独立子项目存档。

## 这是什么

「Read You Like a Book」——石头剪刀布的机器预测演示程序。
五个统计模型（BASELINE / FREQUENCY / MARKOV-1 / MARKOV-2 / REACT）同时观察玩家的出拳序列，
每局 60 回合，局末报告最准模型的命中率，并写入可读性排行榜。
全部是计数统计，没有神经网络。

- 运行：双击 `mindreader.exe`（Windows）
- 构建：`build.bat`（raylib）
- 测试：`build_test.bat` → `tests/test_core.cpp`

## 为什么从 OrbDuel 分出来

OrbDuel 已定为 **C++ 冻结版本**：后续玩法与内容迁往 Godot 重写。
本程序与 OrbDuel 无代码依赖，作为早期项目单独存档，现挂在本仓库的 `mindreader/` 下。

## 与 OrbDuel 的关系

OrbDuel 的「五个只读预测模型各自下注」设计（见 OrbDuel `docs/STATUS.md`
2026-11-16（三）夺冠预测）源自本程序的经验。
