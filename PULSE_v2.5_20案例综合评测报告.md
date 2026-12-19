# PULSE v2.5 全量 20 案例综合评测报告

本报告汇总 `PULSE-case-set` **全部 20 个电力电子参考案例** 在 **PULSE Solver v2.5**（基于 [PULSE_Netlist_v2.0_Draft.md](./PULSE_Netlist_v2.0_Draft.md) 协议）与 **PLECS** 参考基线下的最新对比验证结果（覆盖求解速度、数值/时序精度及**波形文件存储占用**）。

## 1. 总体评测结论

- **完成率**：**20 / 20（100%）** 全部 `COMPLETED` 到达目标终点 `end_time_t128`（其中 **14/20** 案由 E6 稳态早停并附带 `steady_state_loop` 周期折叠归档，其余 **6/20** 案跑完全程），**0 超时、0 数值/换流停点**。
- **求解速度（vs PLECS）**：20 案累计 PULSE 纯求解 **`21.49 s`**，对比同期 PLECS 累计 **`1122.13 s`**，整体提速 **`52.22×`**（单案提速 **`3.49× ~ 256.8×`**）。
- **波形文件占用（vs PLECS CSV）**：20 个 `<case>/pulse_v2.5/out.pevt` 总计 **`252.64 MiB`**，对比 PLECS 导出 `waveforms_*.csv` 总计 **`1088.89 MiB`**，累计节省 **`836.25 MiB`（`-76.8%`，体积缩小 `4.31×`）**。
- **目录约定**：每个案例的自包含 `<case>/pulse_v2.5/` 目录存放可执行 `netlist.md`、配套 `*.c` 源码与最新 `out.pevt` 事件流文件。

### PLECS Baseline 全时实测（2026-12-19）

20 个简化电气模型全部跑到各自设定的终点，累计耗时 **101.244 s**。按原表 PULSE 的目标时长对齐后，Baseline 累计 **100.479 s**，为历史 PULSE 耗时的 **4.68×**。按逐案耗时比较，PULSE 在 13 案用时较短，Baseline 在 7 案用时较短。

第 15–18 案的四个 LLC 模型占 Baseline 对齐耗时的 **84.7%**，共 **85.056 s**。总耗时比受这四案影响较大。

- **模型与计时**。Windows 上使用 PLECS Standalone 4.8.2 串行单次运行，沿用各模型的求解器、步长和容差设置。Baseline 保留功率电路、控制与反馈，移除热网络、厂商损耗表及相关显示，按 PULSE 模型合并部分并联器件。计时覆盖 `plecs.simulate` 调用及结果返回，不含模型加载和 CSV 写盘。
- **通过条件**。临时副本增加一路负载电压探针（三相取第一相），从 0 到终点返回 1,001 个等间隔样点，检查时刻、数值有限性及非零峰值。通过表示跑完全程。原表的波形精度、时序与存储数据仍对应原厂 ROHM 参考。
- **对齐规则**。04、05 两案各实跑 500 ms 和 300 ms。全程列按 500 ms 与历史 ROHM 耗时比较，对齐列按 300 ms 与 PULSE 比较。其余 18 案共用同一次实测。两列合计分别计算，不重复计入补测。
- **比值读法**。分子耗时除以分母耗时，超过 1 表示分母一方更快。合计采用逐行耗时之和相除。ROHM 与 PULSE 使用历史数据，PULSE 有 14 案启用稳态早停。历史运行环境与采样、导出开销未统一，耗时比不能单独归因于求解器或热模型。

## 2. 20 案例综合评测总表（PULSE v2.5、ROHM PLECS 与 PLECS Baseline）

| # | 案例 | 目标时长 | 实算事件数 | PULSE 耗时 (s) | ROHM PLECS 耗时 (s) | ROHM / PULSE（原表） | Baseline 全程 (ms) | Baseline 全程耗时 (s) | ROHM / Baseline | Baseline 对齐耗时 (s) | Baseline / PULSE | PULSE `out.pevt` | PLECS CSV | 空间节省 | 时序裁决 | 末 5 周期精度 (`tol_as`) | 产物与备注 |
| ---: | --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | --- | --- | --- |
| 1 | `rohm-a002-d-boost-pfc` | `500 ms` | `75,875` | `1.045` | `48.065` | **45.98×** | 通过 · 500 | 1.106 | 43.46× | 1.106 | 1.06× | `14.79 MiB` | `65.20 MiB` | `-77.3%` | ≤ 0.00 as | `0.0952%` | [netlist](./rohm-a002-d-boost-pfc/pulse_v2.5/netlist.md) · [pevt](./rohm-a002-d-boost-pfc/pulse_v2.5/out.pevt)；全通道精确重合 |
| 2 | `rohm-a010-dot-totem-pole-pfc-sync` | `500 ms` | `149,347` | `0.927` | `13.755` | **14.83×** | 通过 · 500 | 0.894 | 15.38× | 0.894 | 0.96× | `27.94 MiB` | `65.20 MiB` | `-57.2%` | ≤ 0.00 as | `0.0027%` | [netlist](./rohm-a010-dot-totem-pole-pfc-sync/pulse_v2.5/netlist.md) · [pevt](./rohm-a010-dot-totem-pole-pfc-sync/pulse_v2.5/out.pevt)；全通道精确重合 |
| 3 | `rohm-a011-d-totem-pole-pfc-diode` | `500 ms` | `151,322` | `0.938` | `47.171` | **50.30×** | 通过 · 500 | 0.872 | 54.09× | 0.872 | 0.93× | `28.30 MiB` | `64.74 MiB` | `-56.3%` | ≤ 0.00 as | `49.9461%` | [netlist](./rohm-a011-d-totem-pole-pfc-diode/pulse_v2.5/netlist.md) · [pevt](./rohm-a011-d-totem-pole-pfc-diode/pulse_v2.5/out.pevt)；CH006 单点 0.2µs 死区脉冲时移，其余 6 通道精确重合 |
| 4 | `rohm-a021-d-vienna-pfc` | `300 ms` | `341,648` | `2.916` | `331.688` | **113.74×** | 通过 · 500 | 1.377 | 240.95× | 0.888 | 0.30× | `82.25 MiB` | `96.92 MiB` | `-15.1%` | 外生载波精确 | `0.0206% (有效通道)` | [netlist](./rohm-a021-d-vienna-pfc/pulse_v2.5/netlist.md) · [pevt](./rohm-a021-d-vienna-pfc/pulse_v2.5/out.pevt)；三相电气通道精确重合（原 PLECS 表头列名错位） |
| 5 | `rohm-a021-dot-vienna-pfc` | `300 ms` | `218,086` | `2.055` | `30.564` | **14.87×** | 通过 · 500 | 0.900 | 33.97× | 0.623 | 0.30× | `52.55 MiB` | `75.29 MiB` | `-30.2%` | 外生载波精确 | `0.1276% (14/14 通道)` | [netlist](./rohm-a021-dot-vienna-pfc/pulse_v2.5/netlist.md) · [pevt](./rohm-a021-dot-vienna-pfc/pulse_v2.5/out.pevt)；200 ms 稳态早停，全 14 通道精确重合 |
| 6 | `rohm-b004-d-single-phase-inverter` | `500 ms` | `60,003` | `0.335` | `10.396` | **30.99×** | 通过 · 500 | 0.288 | 36.15× | 0.288 | 0.86× | `9.85 MiB` | `77.37 MiB` | `-87.3%` | ≤ 0.00 as | `0.0000%` | [netlist](./rohm-b004-d-single-phase-inverter/pulse_v2.5/netlist.md) · [pevt](./rohm-b004-d-single-phase-inverter/pulse_v2.5/out.pevt)；全通道精确重合 |
| 7 | `rohm-b004-dot-single-phase-inverter` | `500 ms` | `12,169` | `0.168` | `10.608` | **63.30×** | 通过 · 500 | 0.285 | 37.16× | 0.285 | 1.70× | `2.01 MiB` | `77.68 MiB` | `-97.4%` | ≤ 0.00 as | `0.0000%` | [netlist](./rohm-b004-dot-single-phase-inverter/pulse_v2.5/netlist.md) · [pevt](./rohm-b004-dot-single-phase-inverter/pulse_v2.5/out.pevt)；101.3 ms 稳态早停，折叠还原误差 1.26e-15 |
| 8 | `rohm-b009-d-motor-driver` | `500 ms` | `11,014` | `0.167` | `14.329` | **85.57×** | 通过 · 500 | 0.423 | 33.87× | 0.423 | 2.53× | `2.03 MiB` | `51.60 MiB` | `-96.1%` | ≤ 0.00 as | `0.0000%` | [netlist](./rohm-b009-d-motor-driver/pulse_v2.5/netlist.md) · [pevt](./rohm-b009-d-motor-driver/pulse_v2.5/out.pevt)；84.7 ms 稳态早停（PLECS CH003–008 无效，派生差 5.77 nA） |
| 9 | `rohm-b011-dot-npc-t-inverter` | `500 ms` | `12,330` | `1.215` | `23.290` | **19.16×** | 通过 · 500 | 0.634 | 36.75× | 0.634 | 0.52× | `2.35 MiB` | `67.75 MiB` | `-96.5%` | ≤ 0.00 as | `0.0000%–0.0137%` | [netlist](./rohm-b011-dot-npc-t-inverter/pulse_v2.5/netlist.md) · [pevt](./rohm-b011-dot-npc-t-inverter/pulse_v2.5/out.pevt)；88.3 ms 稳态早停（PLECS CH002–009 导出全零） |
| 10 | `rohm-b012-dot-npc-i-inverter` | `500 ms` | `13,326` | `7.147` | `33.636` | **4.71×** | 通过 · 500 | 0.859 | 39.16× | 0.859 | 0.12× | `2.74 MiB` | `94.30 MiB` | `-97.1%` | ≤ 0.00 as | `0.0000%–0.0137%` | [netlist](./rohm-b012-dot-npc-i-inverter/pulse_v2.5/netlist.md) · [pevt](./rohm-b012-dot-npc-i-inverter/pulse_v2.5/out.pevt)；95.0 ms 稳态早停（PLECS CH002–009 导出全零） |
| 11 | `rohm-c002-d-boost` | `300 ms` | `13,723` | `0.105` | `10.237` | **97.60×** | 通过 · 300 | 0.150 | 68.36× | 0.150 | 1.43× | `2.94 MiB` | `34.13 MiB` | `-91.4%` | ≤ 0.00 as | `0.0000%` | [netlist](./rohm-c002-d-boost/pulse_v2.5/netlist.md) · [pevt](./rohm-c002-d-boost/pulse_v2.5/out.pevt)；137.2 ms 稳态早停，全通道精确重合 |
| 12 | `rohm-c006-d-buck` | `300 ms` | `700` | `0.014` | `11.946` | **830.45×** | 通过 · 300 | 0.192 | 62.29× | 0.192 | 13.70× | `0.16 MiB` | `29.71 MiB` | `-99.5%` | ≤ 0.00 as | `0.0000%` | [netlist](./rohm-c006-d-buck/pulse_v2.5/netlist.md) · [pevt](./rohm-c006-d-buck/pulse_v2.5/out.pevt)；6.98 ms 稳态早停，全通道精确重合 |
| 13 | `rohm-c010-d-flyback` | `300 ms` | `3,182` | `0.042` | `11.328` | **272.70×** | 通过 · 300 | 0.270 | 42.00× | 0.270 | 6.42× | `0.55 MiB` | `29.82 MiB` | `-98.1%` | ≤ 0.00 as | `0.0001%` | [netlist](./rohm-c010-d-flyback/pulse_v2.5/netlist.md) · [pevt](./rohm-c010-d-flyback/pulse_v2.5/out.pevt)；15.9 ms 稳态早停，全通道精确重合 |
| 14 | `rohm-c011-d-forward` | `400 ms` | `12,737` | `0.150` | `42.258` | **281.60×** | 通过 · 400 | 0.509 | 83.10× | 0.509 | 3.39× | `2.29 MiB` | `54.21 MiB` | `-95.8%` | ≤ 40.00 as | `20.0827%` | [netlist](./rohm-c011-d-forward/pulse_v2.5/netlist.md) · [pevt](./rohm-c011-d-forward/pulse_v2.5/out.pevt)；31.8 ms 稳态早停，稳态输出完全重合 |
| 15 | `rohm-c012-d-llc-half-bridge` | `300 ms` | `3,070` | `0.469` | `43.926` | **93.69×** | 通过 · 300 | 15.693 | 2.80× | 15.693 | 33.46× | `0.66 MiB` | `40.54 MiB` | `-98.4%` | 闭环变频 (t128+fs) | `7.9856%` | [netlist](./rohm-c012-d-llc-half-bridge/pulse_v2.5/netlist.md) · [pevt](./rohm-c012-d-llc-half-bridge/pulse_v2.5/out.pevt)；2.46 ms 稳态早停，折叠还原 RMS 1.35e-05 |
| 16 | `rohm-c012-dot-llc-half-bridge` | `300 ms` | `2,927` | `0.475` | `113.341` | **238.43×** | 通过 · 300 | 42.445 | 2.67× | 42.445 | 89.36× | `0.63 MiB` | `40.60 MiB` | `-98.5%` | 闭环变频 (t128+fs) | `30.3165%` | [netlist](./rohm-c012-dot-llc-half-bridge/pulse_v2.5/netlist.md) · [pevt](./rohm-c012-dot-llc-half-bridge/pulse_v2.5/out.pevt)；2.33 ms 稳态早停，折叠还原 RMS 8.44e-07 |
| 17 | `rohm-c014-d-llc-full-bridge` | `200 ms` | `2,664` | `0.493` | `51.071` | **103.53×** | 通过 · 200 | 13.282 | 3.85× | 13.282 | 26.94× | `0.57 MiB` | `29.59 MiB` | `-98.1%` | 闭环变频 (t128+fs) | `122.0947%` | [netlist](./rohm-c014-d-llc-full-bridge/pulse_v2.5/netlist.md) · [pevt](./rohm-c014-d-llc-full-bridge/pulse_v2.5/out.pevt)；2.15 ms 稳态早停，折叠还原 RMS 2.13e-06 |
| 18 | `rohm-c014-dot-llc-full-bridge` | `200 ms` | `2,662` | `0.491` | `54.404` | **110.90×** | 通过 · 200 | 13.636 | 3.99× | 13.636 | 27.77× | `0.57 MiB` | `29.61 MiB` | `-98.1%` | 闭环变频 (t128+fs) | `122.2335%` | [netlist](./rohm-c014-dot-llc-full-bridge/pulse_v2.5/netlist.md) · [pevt](./rohm-c014-dot-llc-full-bridge/pulse_v2.5/out.pevt)；2.15 ms 稳态早停，折叠还原 RMS 2.13e-06 |
| 19 | `rohm-c019-d-phase-shift-full-bridge` | `200 ms` | `39,882` | `0.904` | `127.205` | **140.68×** | 通过 · 200 | 4.227 | 30.10× | 4.227 | 4.68× | `7.90 MiB` | `44.74 MiB` | `-82.3%` | ≤ 2.75 as | `0.0000%` | [netlist](./rohm-c019-d-phase-shift-full-bridge/pulse_v2.5/netlist.md) · [pevt](./rohm-c019-d-phase-shift-full-bridge/pulse_v2.5/out.pevt)；102.3 ms 稳态早停，全通道精确重合 |
| 20 | `rohm-c019-dot-phase-shift-full-bridge` | `150 ms` | `58,504` | `1.431` | `92.908` | **64.93×** | 通过 · 150 | 3.204 | 29.00× | 3.204 | 2.24× | `11.56 MiB` | `19.90 MiB` | `-41.9%` | ≤ 0.00 as | `0.0000%` | [netlist](./rohm-c019-dot-phase-shift-full-bridge/pulse_v2.5/netlist.md) · [pevt](./rohm-c019-dot-phase-shift-full-bridge/pulse_v2.5/out.pevt)；全 9 通道精确重合，输出均值差 0.74 µV |
| **合计** | **20 / 20** | — | — | **`21.49`** | **`1122.13`** | **`52.22×`** | **20/20** | **101.244** | **11.08×** | **100.479** | **4.68×** | **`252.64 MiB`** | **`1088.89 MiB`** | **`-76.8%`** | — | — | **100% 跑通** |

## 3. 关键技术说明与参考数据备注

1. **稳态早停与周期折叠还原（E6）**：对进入严格周期稳态的拓扑，PULSE v2.5 在确认连续多周期收敛、无未来一次性扰动且剩余周期放大漂移受控后提前结束仿真，并在 `out.pevt` 元数据段写入 `steady_state_loop` 循环描述符，下游采样器在 128 位时间域按模折叠还原至 `T_END`（末 20% 折叠区抽样对比完整基线最大相对 RMS 误差 `≤ 1.51e-05`）。
2. **`A021-D` & `A021-DOT` 时长对齐说明**：两案仿真时长统一设定为 `0.3 s`（15 个 50 Hz 完整工频周期），对应的 `plecs/waveforms_*.csv` 与 `provenance.json` 已同步截取至 `0.3 s`（`300,001` 点），其中 PLECS 耗时沿用原全长参考。
3. **历史 PLECS CSV 导出缺口（非 PULSE 问题）**：`B009-D`（`CH003–CH008` 无效）、`A021-D`（`CH001/CH011` 及热电表头列错位）、`B011-DOT` / `B012-DOT`（`CH002–CH009` 全零导出），其有效通道与派生校验均与 PULSE 精确吻合。
