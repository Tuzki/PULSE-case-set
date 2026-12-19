# PLECS Baseline · RADAU 基准测试（最大步长 100 ns）

**20 个案例全部通过**，累计仿真时长 1.75 s，计算耗时 **440.019 s**，同名 CSV 合计 **1,357.36 MB**。耗时最长的案例为 20-PSFB-Module，用时 60.486 s。

## 统一配置与计时方法

- Windows 上使用 PLECS Standalone 4.8.2，RADAU 变步长求解。最大步长 100 ns，RelTol 为 1e-6，AbsTol 和 InitStep 均为 Auto，ZCStepSize 为 1 ns。
- 先将各案从 0 仿真至 100 ms。CSV 超过 100 MB 的 04、05、08、09、10 号改为 50 ms 重跑，其余 15 案保留 100 ms。合计只统计各案最终采用的一次运行。
- 表中的 2% 联合稳态时间取自此前的长时仿真。01、02、03 号的历史稳态时间分别为 397、245、146 ms，本轮波形未覆盖这些时刻。
- 各案串行运行，计算耗时从调用 `plecs.simulate()` 到 PLECS 返回，包括仿真期间的原生 CSV 写入。服务启动、模型加载和返回后的文件操作及校验均不计时。
- 按 100 ns 等间隔采样，保留起点和终点。沿用上轮测量通道，时间列不计入通道数。逐案核对表头、时间网格和全部测量值，确认各通道数值有限且峰值非零。1 MB = 1,000,000 字节。

09 号 TNPC 在三相 PWM 输入端各加入一个 ±1e-12 的 Dead Zone，消除调制波与载波在零点接触时的浮点残差。功率管死区仍为 1 µs。表中该案的波形大小和计算耗时来自修正后的 50 ms 复测，2% 稳态时间沿用修正前的长时测量结果。

16、18 号 LLC 沿用 10,000 次连续过零诊断上限（MaxConsecutiveZCs），保留过零检测。

## 逐案结果

| 模型 | 2% 稳态 (ms) | 仿真终点 (ms) | 通道数 | CSV 大小 (MB) | 计算耗时 (s) |
|---|---:|---:|---:|---:|---:|
| [01-Boost-PFC](./01-Boost-PFC.plecs) | 397 | 100 | 3 | 79.34 | 17.630 |
| [02-Totem-Pole-Active](./02-Totem-Pole-Active.plecs) | 245 | 100 | 3 | 78.05 | 12.786 |
| [03-Totem-Pole-Passive](./03-Totem-Pole-Passive.plecs) | 146 | 100 | 3 | 77.78 | 12.445 |
| [04-Vienna-PFC-Discrete](./04-Vienna-PFC-Discrete.plecs) | 10 | 50 | 7 | 78.21 | 17.937 |
| [05-Vienna-PFC-Module](./05-Vienna-PFC-Module.plecs) | 6 | 50 | 7 | 77.24 | 18.060 |
| [06-H-Bridge-Discrete](./06-H-Bridge-Discrete.plecs) | 4 | 100 | 3 | 62.12 | 7.874 |
| [07-H-Bridge-Module](./07-H-Bridge-Module.plecs) | 4 | 100 | 3 | 62.12 | 7.971 |
| [08-3Ph-Motor-Inverter](./08-3Ph-Motor-Inverter.plecs) | 6 | 50 | 6 | 69.73 | 6.245 |
| [09-3L-TNPC](./09-3L-TNPC.plecs) | 6 | 50 | 7 | 71.51 | 8.839 |
| [10-3L-NPC](./10-3L-NPC.plecs) | 6 | 50 | 7 | 71.03 | 9.440 |
| [11-Boost](./11-Boost.plecs) | 44 | 100 | 2 | 59.29 | 7.931 |
| [12-Buck](./12-Buck.plecs) | 1.8 | 100 | 2 | 59.28 | 9.417 |
| [13-Flyback](./13-Flyback.plecs) | 4 | 100 | 2 | 59.81 | 8.077 |
| [14-Forward](./14-Forward.plecs) | 8.8 | 100 | 2 | 58.05 | 7.894 |
| [15-HB-LLC-Discrete](./15-HB-LLC-Discrete.plecs) | 0.4 | 100 | 3 | 67.18 | 28.911 |
| [16-HB-LLC-Module](./16-HB-LLC-Module.plecs) | 0.4 | 100 | 3 | 67.29 | 54.742 |
| [17-FB-LLC-Discrete](./17-FB-LLC-Discrete.plecs) | 0.4 | 100 | 3 | 67.62 | 41.321 |
| [18-FB-LLC-Module](./18-FB-LLC-Module.plecs) | 0.4 | 100 | 3 | 67.64 | 41.819 |
| [19-PSFB-Discrete](./19-PSFB-Discrete.plecs) | 2.6 | 100 | 3 | 62.03 | 60.193 |
| [20-PSFB-Module](./20-PSFB-Module.plecs) | 3 | 100 | 3 | 62.03 | 60.486 |
| **合计** | — | 1750 | — | **1,357.36** | **440.019** |

13-Flyback 的原生文件少了终点。表中使用复测耗时，终点取自同次复测的 PLECS 返回值，返回后补写末行不计时。
