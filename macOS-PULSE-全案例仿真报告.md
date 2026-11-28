# PULSE-case-set macOS 全案例运行报告

运行日期 2026-11-28 · Apple Silicon macOS · PULSE V1.2.0-pre

## 结论

已登记 20 个案例。10 个跑到各自网表设定的终点，9 个失败（含 1 个超时），1 个无网表。10 个案例具备逐通道十点比较数据。

## 案例汇总

| 案例 | PLECS 实耗（s） | PLECS 仿真到（s） | PULSE 结果 | PULSE 求解实耗（s） | PULSE CLI 实耗（s） | 超时线（s） | PULSE 到达 / 原定终点（s） | 十点最大绝对误差 | 比较通道 / 参考通道 | 失败诊断 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| [A-002-D](rohm-a002-d-boost-pfc/provenance.json) | 48.0654 | 0.5 | 失败 | 5.088019 | 5.13994 | 240.327 | 0.029977513 / 0.08 | 不比较 | — | ALL_EVENT_ALGORITHMS_FAILED |
| [A-010-DOT](rohm-a010-dot-totem-pole-pfc-sync/provenance.json) | 13.75547 | 0.5 | 失败 | 0.196026 | 0.2082209 | 68.77734 | 0.0005 / 0.001 | 不比较 | — | ALL_EVENT_ALGORITHMS_FAILED |
| [A-011-D](rohm-a011-d-totem-pole-pfc-diode/provenance.json) | 47.17102 | 0.5 | 成功 | 14.58624 | 15.71372 | 235.8551 | 0.5 / 0.5 | 249.44302 V · CH006 @ 0.5 s | 7/7 | — |
| [A-021-D](rohm-a021-d-vienna-pfc/provenance.json) | 331.6879 | 0.5 | 成功 | 116.3595 | 121.6152 | 1658.44 | 0.5 / 0.5 | 781.47831 V · CH001 @ 0.444444 s | 14/18 | — |
| [A-021-DOT](rohm-a021-dot-vienna-pfc/provenance.json) | 30.56446 | 0.5 | 失败 | 37.97129 | 38.87053 | 152.8223 | 0.146083 / 0.5 | 不比较 | — | ALL_EVENT_ALGORITHMS_FAILED |
| [B-004-D](rohm-b004-d-single-phase-inverter/provenance.json) | 10.39601 | 0.5 | 成功 | 5.69955 | 6.006482 | 51.98005 | 0.5 / 0.5 | 1.4954313e-05 V · CH006 @ 0.5 s | 10/10 | — |
| [B-004-DOT](rohm-b004-dot-single-phase-inverter/provenance.json) | 10.608 | 0.5 | 成功 | 5.763993 | 6.052497 | 53.03999 | 0.5 / 0.5 | 1.5049456e-05 V · CH008 @ 0.444444 s | 10/10 | — |
| [B-009-D](rohm-b009-d-motor-driver/provenance.json) | 14.32939 | 0.5 | 成功 | 0.2524459 | 0.2650386 | 71.64693 | 0.002 / 0.002 | 399.98038 V · CH005 @ 0.000222 s | 12/12 · 网表短窗口 | — |
| [B-011-DOT](rohm-b011-dot-npc-t-inverter/provenance.json) | 23.28978 | 0.5 | 成功 | 0.868858 | 0.8793539 | 116.4489 | 0.002003 / 0.002003 | 399.89468 V · CH006 @ 0.00089 s | 17/17 · 网表短窗口 | — |
| [B-012-DOT](rohm-b012-dot-npc-i-inverter/provenance.json) | 33.63595 | 0.5 | 成功 | 6.10873 | 6.151278 | 168.1798 | 0.020003 / 0.020003 | 299.79739 V · CH004 @ 0.002223 s | 21/21 · 网表短窗口 | — |
| [C-002-D](rohm-c002-d-boost/provenance.json) | 10.23744 | 0.3 | 成功 | 6.211673 | 6.610421 | 51.18721 | 0.3 / 0.3 | 2.8754477e-05 V · CH006 @ 0.066667 s | 7/7 | — |
| [C-006-D](rohm-c006-d-buck/provenance.json) | 11.94645 | 0.3 | 成功 | 5.723236 | 6.013891 | 59.73227 | 0.3 / 0.3 | 401.05032 V · VDS @ 0.1 s | 7/7 | — |
| [C-010-D](rohm-c010-d-flyback/provenance.json) | 11.32823 | 0.3 | 成功 | 7.116892 | 7.547761 | 56.64117 | 0.3 / 0.3 | 1.3954255e-05 V · CH002 @ 0.066667 s | 7/7 | — |
| [C-011-D](rohm-c011-d-forward/provenance.json) | 42.25754 | 0.4 | 失败 | 0.6140896 | 0.6220925 | 211.2877 | 0.0002 / 0.4 | 不比较 | — | ALL_EVENT_ALGORITHMS_FAILED |
| [C-012-D](rohm-c012-d-llc-half-bridge/provenance.json) | 43.92645 | 0.3 | 失败（超时） | — | 673.75 | 219.6323 | — | 不比较 | — | 超时 |
| [C-012-DOT](rohm-c012-dot-llc-half-bridge/provenance.json) | 113.3413 | 0.3 | 失败 | 3.310744 | 3.331637 | 566.7067 | 3.3465772e-05 / 0.3 | 不比较 | — | ALL_EVENT_ALGORITHMS_FAILED |
| [C-014-D](rohm-c014-d-llc-full-bridge/provenance.json) | 51.07112 | 0.2 | 失败 | 2.817041 | 2.832515 | 255.3556 | 8e-06 / 0.2 | 不比较 | — | ALL_EVENT_ALGORITHMS_FAILED |
| [C-014-DOT](rohm-c014-dot-llc-full-bridge/provenance.json) | 54.40398 | 0.2 | 失败 | 2.305682 | 2.325634 | 272.0199 | 8e-06 / 0.2 | 不比较 | — | ALL_EVENT_ALGORITHMS_FAILED |
| [C-019-D](rohm-c019-d-phase-shift-full-bridge/provenance.json) | 127.2048 | 0.2 | 失败 | 0.4891752 | 0.5008216 | 636.0238 | 1.0000001e-07 / 0.001 | 不比较 | — | ALL_EVENT_ALGORITHMS_FAILED |
| [C-019-DOT](rohm-c019-dot-phase-shift-full-bridge/provenance.json) | 92.90766 | 0.15 | 无网表 | — | — | 464.5383 | — | — | — | — |

## 计时与比较方法

- PLECS 实耗取案例各自 `provenance.json` 中的 `plecs_simulate_rpc_seconds`，记录于参考 CSV 的既有 PLECS 4.8.2 导出运行。PULSE 为本机本次运行，两边的环境与计时范围可能不同。
- PULSE 直接使用各案 `pulse/netlist.md` 的字节级副本，在临时目录按原有源码编译 C 模块。保持原 `.TRAN`、原输出通道和默认求解策略。求解实耗取报告 `run_seconds`。CLI 实耗从启动计到退出，包含加载和输出写盘，C 编译在计时前完成。长耗时 LLC 案例并行执行，相关墙钟耗时受本机并发负载影响。
- 按 `provenance.json` 列表顺序读取和校验参考 CSV 分片 SHA-256。按参考通道名称匹配 PULSE 波形。取双方都有输出的时段，在 PLECS 原始采样行里按等行距选 10 个互异点（含两端，最近行取整）。PULSE 模拟量在同一时刻线性插值，数字量用前值保持，只在双方覆盖范围内比较。
- 每通道记录 10 点中最大的 `|PULSE − PLECS|` 及对应时间、原值。汇总列展示所有可比通道中绝对误差数值最大的点，并保留该通道单位。不同单位的数值排序仅用于定位该点。缺通道或公共时段不足十点时明确列出。
- PULSE CLI 实耗超过对应 PLECS 实耗的 5 倍记为超时失败。C012-D 在五倍规则补充后终止，表内是实际运行至终止时的耗时。终止前未输出求解器内部耗时或到达的仿真时刻。
- 只有成功跑完网表时长且未超时的案例才比较精度。提前停止或超时均按失败处理，精度列填「不比较」。原网表设定较短时，在它与参考波形的共同窗口内比较。A002 的网表采用 20 µs ZOH，PLECS 参考采用原厂连续控制。开关边沿和不同模型条件可能影响十点误差。成功表示跑完网表设定的时长。
- 案例库 Git 提交 `13660577132de41c37c1c47576c02941d21c532a`。本机 PULSE 求解器 SHA-256 `dfc5ef8987457d87f75bbbd435f4d4559501ff14df4aeb192ce5e55e51fde005`。

## 各通道十点中的最大误差

### A-002-D

诊断 **ALL_EVENT_ALGORITHMS_FAILED**。

- 策略 0 · `compile_or_propagate` · `UNPREDICTED_GUARD_JUMP` · a noncandidate threshold is already beyond its legal side; explicit transition dynamics are required
- 策略 1 · `compile_or_propagate` · `UNPREDICTED_GUARD_JUMP` · a noncandidate threshold is already beyond its legal side; explicit transition dynamics are required
- 策略 2 · `compile_or_propagate` · `UNPREDICTED_GUARD_JUMP` · a noncandidate threshold is already beyond its legal side; explicit transition dynamics are required

不比较。

### A-010-DOT

诊断 **ALL_EVENT_ALGORITHMS_FAILED**。

- 策略 0 · `event_closure` · `CANDIDATE_LINEAR_RESIDUAL` · candidate point reconstruction exceeds its rounding budget; backward=1.0405286059632482e-10, equation=12, residual=1.4338136765901091e-16, scale=1.3779666107908541e-06
- 策略 1 · `event_closure` · `CANDIDATE_LINEAR_RESIDUAL` · candidate point reconstruction exceeds its rounding budget; backward=0.18021923002280321, equation=17, residual=4.6213253561203495e-08, scale=2.5642798249307864e-07
- 策略 2 · `event_closure` · `CANDIDATE_LINEAR_RESIDUAL` · candidate point reconstruction exceeds its rounding budget; backward=1.0405286059632479e-10, equation=12, residual=1.4338136765901089e-16, scale=1.3779666107908541e-06

不比较。

### A-011-D

10 个 PLECS 采样时刻（s）  0、0.055556、0.111111、0.166667、0.222222、0.277778、0.333333、0.388889、0.444444、0.5

| 通道 | 单位 | 第几个点 | 时刻（s） | PLECS | PULSE | 最大绝对误差 |
| --- | --- | --- | --- | --- | --- | --- |
| CH001 | A | 8 | 0.388889 | 6.6182358 | 6.6294508 | 0.011215021 |
| CH002 | V | 9 | 0.444444 | 306.39272 | 306.39273 | 1.1499915e-05 |
| CH003 | A | 10 | 0.5 | 4.9887142 | 4.9888606 | 0.00014636748 |
| CH004 | V | 10 | 0.5 | 498.87142 | 498.88605 | 0.014623397 |
| CH005 | A | 6 | 0.277778 | 11.429576 | 11.436757 | 0.0071809455 |
| CH006 | V | 10 | 0.5 | 0 | 249.44302 | 249.44302 |
| CH007 | A | 6 | 0.277778 | 11.429576 | 11.436758 | 0.0071818992 |

### A-021-D

10 个 PLECS 采样时刻（s）  0、0.055556、0.111111、0.166667、0.222222、0.277778、0.333333、0.388889、0.444444、0.5

| 通道 | 单位 | 第几个点 | 时刻（s） | PLECS | PULSE | 最大绝对误差 |
| --- | --- | --- | --- | --- | --- | --- |
| CH003 | V | 9 | 0.444444 | 306.39272 | 306.39273 | 1.1499915e-05 |
| CH004 | V | 6 | 0.277778 | 306.40404 | 306.40402 | 1.4547899e-05 |
| CH005 | V | 5 | 0.222222 | -306.40404 | -306.40402 | 1.4547901e-05 |
| CH008 | A | 3 | 0.111111 | -15.832385 | -16.146761 | 0.31437563 |
| CH009 | A | 9 | 0.444444 | -12.226968 | -12.464108 | 0.23714061 |
| CH010 | A | 6 | 0.277778 | -11.504536 | -11.774549 | 0.27001246 |
| CH011 | A | 9 | 0.444444 | 800.22746 | 18.755476 | 781.47198 |
| CH001 | V | 9 | 0.444444 | 18.755331 | 800.23364 | 781.47831 |
| CH012 | V | 4 | 0.166667 | 0 | 407.90176 | 407.90176 |
| CH013 | A | 2 | 0.055556 | 32.634285 | -35.224892 | 67.859177 |
| CH014 | A | 8 | 0.388889 | 32.421064 | -3.9659179e-07 | 32.421064 |
| CH002 | A | 3 | 0.111111 | -15.832385 | -16.146761 | 0.31437563 |
| CH006 | A | 9 | 0.444444 | -12.226968 | -12.464108 | 0.23714061 |
| CH007 | A | 6 | 0.277778 | -11.504536 | -11.774549 | 0.27001246 |

PULSE 波形缺少的参考通道  MOS_JUNCTION_TEMP_C、MOS_HEATSINK_TEMP_C、DIODE_JUNCTION_TEMP_C、DIODE_HEATSINK_TEMP_C

### A-021-DOT

诊断 **ALL_EVENT_ALGORITHMS_FAILED**。

- 策略 0 · `event_closure` · `CANDIDATE_LINEAR_RESIDUAL` · candidate point reconstruction exceeds its rounding budget; backward=9.1444474505917785e-09, equation=83, residual=4.4348211844037853e-14, scale=4.8497421067434624e-06
- 策略 1 · `compile_or_propagate` · `UNPREDICTED_GUARD_JUMP` · a noncandidate threshold is already beyond its legal side; explicit transition dynamics are required
- 策略 2 · `event_closure` · `CANDIDATE_LINEAR_RESIDUAL` · candidate point reconstruction exceeds its rounding budget; backward=1.8102872244635929e-08, equation=83, residual=8.7794279121284502e-14, scale=4.8497430647945312e-06

不比较。

### B-004-D

10 个 PLECS 采样时刻（s）  0、0.055556、0.111111、0.166667、0.222222、0.277778、0.333333、0.388889、0.444444、0.5

| 通道 | 单位 | 第几个点 | 时刻（s） | PLECS | PULSE | 最大绝对误差 |
| --- | --- | --- | --- | --- | --- | --- |
| CH001 | V | 1 | 0 | 400 | 400 | 0 |
| CH002 | A | 4 | 0.166667 | 14.328806 | 14.328807 | 4.5508795e-07 |
| CH003 | A | 5 | 0.222222 | -3.8027157 | -3.8027153 | 4.4020496e-07 |
| CH004 | A | 9 | 0.444444 | 11.597741 | 11.597742 | 1.2522287e-06 |
| CH005 | A | 4 | 0.166667 | 14.328806 | 14.328807 | 4.5508795e-07 |
| CH006 | V | 10 | 0.5 | 400.75606 | 400.75607 | 1.4954313e-05 |
| CH007 | V | 5 | 0.222222 | 400.24718 | 400.24716 | 1.4657977e-05 |
| CH008 | V | 8 | 0.388889 | 399.35609 | 399.35608 | 8.1668716e-06 |
| CH009 | A | 4 | 0.166667 | 14.328806 | 14.328807 | 4.5508795e-07 |
| CH010 | A | 5 | 0.222222 | -3.8027157 | -3.8027153 | 4.4020496e-07 |

### B-004-DOT

10 个 PLECS 采样时刻（s）  0、0.055556、0.111111、0.166667、0.222222、0.277778、0.333333、0.388889、0.444444、0.5

| 通道 | 单位 | 第几个点 | 时刻（s） | PLECS | PULSE | 最大绝对误差 |
| --- | --- | --- | --- | --- | --- | --- |
| CH001 | A | 2 | 0.055556 | 13.775557 | 13.775558 | 1.2238768e-06 |
| CH002 | V | 1 | 0 | 400 | 400 | 0 |
| CH003 | A | 9 | 0.444444 | 11.63676 | 11.636761 | 5.3629652e-07 |
| CH004 | A | 5 | 0.222222 | -3.7978356 | -3.7978351 | 4.7252414e-07 |
| CH005 | V | 8 | 0.388889 | 399.84035 | 399.84033 | 1.336777e-05 |
| CH006 | A | 6 | 0.277778 | -13.047968 | -13.047969 | 4.7209932e-07 |
| CH007 | V | 6 | 0.277778 | 399.89562 | 399.89563 | 1.3629951e-05 |
| CH008 | V | 9 | 0.444444 | 399.90691 | 399.90689 | 1.5049456e-05 |
| CH009 | A | 9 | 0.444444 | 11.63676 | 11.636761 | 5.3629652e-07 |
| CH010 | A | 5 | 0.222222 | -3.7978356 | -3.7978351 | 4.7252414e-07 |

### B-009-D

10 个 PLECS 采样时刻（s）  0、0.000222、0.000444、0.000667、0.000889、0.001111、0.001333、0.001556、0.001778、0.002

| 通道 | 单位 | 第几个点 | 时刻（s） | PLECS | PULSE | 最大绝对误差 |
| --- | --- | --- | --- | --- | --- | --- |
| CH001 | V | 1 | 0 | 600 | 600 | 0 |
| CH002 | A | 2 | 0.000222 | 1.962945 | 1.9629474 | 2.3559825e-06 |
| CH003 | V | 4 | 0.000667 | 0 | -200.00508 | 200.00508 |
| CH004 | V | 4 | 0.000667 | 0 | 399.95444 | 399.95444 |
| CH005 | V | 2 | 0.000222 | 0 | -399.98038 | 399.98038 |
| CH006 | A | 10 | 0.002 | 0 | 4.2461004 | 4.2461004 |
| CH007 | A | 10 | 0.002 | 0 | 7.1662693 | 7.1662693 |
| CH008 | A | 10 | 0.002 | 0 | -11.41237 | 11.41237 |
| CH009 | V | 4 | 0.000667 | 600.00508 | 600.00507 | 1.5672577e-05 |
| CH010 | V | 5 | 0.000889 | 599.98996 | 599.98999 | 3.0312619e-05 |
| CH011 | A | 2 | 0.000222 | 0.18959189 | 0.18959275 | 8.5991985e-07 |
| CH012 | A | 2 | 0.000222 | 0 | 5.9999809e-07 | 5.9999809e-07 |

### B-011-DOT

10 个 PLECS 采样时刻（s）  0、0.000223、0.000445、0.000668、0.00089、0.001113、0.001335、0.001558、0.00178、0.002003

| 通道 | 单位 | 第几个点 | 时刻（s） | PLECS | PULSE | 最大绝对误差 |
| --- | --- | --- | --- | --- | --- | --- |
| CH001 | V | 1 | 0 | 600 | 600 | 0 |
| CH002 | A | 10 | 0.002003 | 0 | 23.246525 | 23.246525 |
| CH003 | A | 10 | 0.002003 | 0 | 23.246525 | 23.246525 |
| CH004 | V | 9 | 0.00178 | 0 | 299.98245 | 299.98245 |
| CH005 | V | 2 | 0.000223 | 0 | 299.96893 | 299.96893 |
| CH006 | V | 5 | 0.00089 | 0 | -399.89468 | 399.89468 |
| CH007 | A | 10 | 0.002003 | 0 | 8.6927195 | 8.6927195 |
| CH008 | A | 10 | 0.002003 | 0 | 14.553802 | 14.553802 |
| CH009 | A | 10 | 0.002003 | 0 | -23.246523 | 23.246523 |
| CH010 | V | 10 | 0.002003 | 599.93046 | 599.93048 | 2.2715771e-05 |
| CH011 | V | 8 | 0.001558 | 300.09049 | 300.09048 | 4.5335643e-06 |
| CH012 | A | 5 | 0.00089 | 0 | 5.9998416e-07 | 5.9998416e-07 |
| CH013 | A | 5 | 0.00089 | 1.9762122 | 1.9762131 | 9.4668737e-07 |
| CH014 | V | 5 | 0.00089 | 0 | -2.3998736e-09 | 2.3998736e-09 |
| CH015 | V | 9 | 0.00178 | 299.94392 | 299.94394 | 1.4274717e-05 |
| CH016 | A | 5 | 0.00089 | 0 | -2.9998418e-07 | 2.9998418e-07 |
| CH017 | A | 5 | 0.00089 | 0 | 2.9998418e-07 | 2.9998418e-07 |

### B-012-DOT

10 个 PLECS 采样时刻（s）  0、0.002223、0.004445、0.006668、0.00889、0.011113、0.013335、0.015558、0.01778、0.020003

| 通道 | 单位 | 第几个点 | 时刻（s） | PLECS | PULSE | 最大绝对误差 |
| --- | --- | --- | --- | --- | --- | --- |
| CH001 | V | 1 | 0 | 600 | 600 | 0 |
| CH002 | A | 4 | 0.006668 | 0 | 29.433487 | 29.433487 |
| CH003 | A | 8 | 0.015558 | 0 | 28.453478 | 28.453478 |
| CH004 | V | 2 | 0.002223 | 0 | 299.79739 | 299.79739 |
| CH005 | V | 4 | 0.006668 | 0 | -299.72635 | 299.72635 |
| CH006 | V | 2 | 0.002223 | 0 | -299.64609 | 299.64609 |
| CH007 | A | 4 | 0.006668 | 0 | 29.433485 | 29.433485 |
| CH008 | A | 10 | 0.020003 | 0 | 29.417089 | 29.417089 |
| CH009 | A | 7 | 0.013335 | 0 | 29.568296 | 29.568296 |
| CH010 | V | 2 | 0.002223 | 299.91762 | 299.9176 | 1.3511108e-05 |
| CH011 | V | 9 | 0.01778 | 299.89238 | 299.8924 | 1.2969849e-05 |
| CH012 | A | 6 | 0.011113 | 0 | 2.9995681e-07 | 2.9995681e-07 |
| CH013 | A | 4 | 0.006668 | 29.433485 | 29.433487 | 1.5077206e-06 |
| CH014 | V | 5 | 0.00889 | 299.66282 | 299.66281 | 1.305844e-05 |
| CH015 | V | 7 | 0.013335 | 299.73228 | 299.73227 | 8.1613325e-06 |
| CH016 | A | 4 | 0.006668 | 29.433485 | 29.433485 | 3.9962805e-07 |
| CH017 | A | 7 | 0.013335 | 16.732659 | 16.73266 | 8.2119584e-07 |
| CH018 | V | 7 | 0.013335 | 299.86614 | 299.86615 | 1.1178123e-05 |
| CH019 | V | 9 | 0.01778 | 300.10762 | 300.1076 | 1.2969849e-05 |
| CH020 | A | 6 | 0.011113 | 2.6995657 | 2.6995661 | 3.8929262e-07 |
| CH021 | A | 7 | 0.013335 | 16.732659 | 16.73266 | 8.2119584e-07 |

### C-002-D

10 个 PLECS 采样时刻（s）  0、0.033333、0.066667、0.1、0.133333、0.166667、0.2、0.233333、0.266667、0.3

| 通道 | 单位 | 第几个点 | 时刻（s） | PLECS | PULSE | 最大绝对误差 |
| --- | --- | --- | --- | --- | --- | --- |
| CH001 | A | 6 | 0.166667 | 8.8833744 | 8.8833771 | 2.7055161e-06 |
| CH002 | V | 5 | 0.133333 | 798.00491 | 798.00488 | 2.7908794e-05 |
| CH003 | A | 5 | 0.133333 | 8.8830909 | 8.8830919 | 1.0733236e-06 |
| CH004 | V | 1 | 0 | 400 | 400 | 0 |
| CH005 | A | 5 | 0.133333 | 8.8830909 | 8.8830929 | 2.0269979e-06 |
| CH006 | V | 3 | 0.066667 | 796.67526 | 796.67529 | 2.8754477e-05 |
| CH007 | A | 5 | 0.133333 | 4.1090138 | 4.109014 | 1.9901463e-07 |

### C-006-D

10 个 PLECS 采样时刻（s）  0、0.033333、0.066667、0.1、0.133333、0.166667、0.2、0.233333、0.266667、0.3

| 通道 | 单位 | 第几个点 | 时刻（s） | PLECS | PULSE | 最大绝对误差 |
| --- | --- | --- | --- | --- | --- | --- |
| VINBUS | V | 1 | 0 | 400 | 400 | 0 |
| IIN | A | 4 | 0.1 | 0 | 19.370815 | 19.370815 |
| VOUT | V | 3 | 0.066667 | 46.718508 | 46.71851 | 1.4921786e-06 |
| IOUT | A | 2 | 0.033333 | 20.277482 | 20.277481 | 4.9747684e-07 |
| VDS | V | 4 | 0.1 | 401.30214 | 0.25182062 | 401.05032 |
| ID | A | 4 | 0.1 | 0 | 19.370815 | 19.370815 |
| IDIODE | A | 4 | 0.1 | 19.370815 | -3.9934113e-07 | 19.370815 |

### C-010-D

10 个 PLECS 采样时刻（s）  0、0.033333、0.066667、0.1、0.133333、0.166667、0.2、0.233333、0.266667、0.3

| 通道 | 单位 | 第几个点 | 时刻（s） | PLECS | PULSE | 最大绝对误差 |
| --- | --- | --- | --- | --- | --- | --- |
| CH001 | A | 2 | 0.033333 | 0 | 4.9004365e-07 | 4.9004365e-07 |
| CH002 | V | 3 | 0.066667 | 489.96269 | 489.96271 | 1.3954255e-05 |
| CH003 | A | 3 | 0.066667 | 9.0019066 | 9.0019064 | 2.3423983e-07 |
| CH004 | V | 1 | 0 | 400 | 400 | 0 |
| CH005 | A | 2 | 0.033333 | 0 | 4.9004365e-07 | 4.9004365e-07 |
| CH006 | V | 3 | 0.066667 | 10.887538 | 10.887538 | 4.3973086e-07 |
| CH007 | A | 1 | 0 | 8.2758621 | 8.2758617 | 3.2885321e-07 |

### C-011-D

诊断 **ALL_EVENT_ALGORITHMS_FAILED**。

- 策略 0 · `event_closure` · `CANDIDATE_LINEAR_RESIDUAL` · candidate point reconstruction exceeds its rounding budget; backward=5.0871716375019667e-12, equation=37, residual=6.9522315137589405e-18, scale=1.366620198640045e-06
- 策略 1 · `event_closure` · `CANDIDATE_LINEAR_RESIDUAL` · candidate point reconstruction exceeds its rounding budget; backward=0.088005100408407394, equation=14, residual=1.4498252962039384e-08, scale=1.6474332617947133e-07
- 策略 2 · `event_closure` · `CANDIDATE_LINEAR_RESIDUAL` · candidate point reconstruction exceeds its rounding budget; backward=5.0871716375019667e-12, equation=37, residual=6.9522315137589405e-18, scale=1.366620198640045e-06

不比较。

### C-012-D

超时。PULSE CLI 实耗 673.75 s，超过 PLECS 实耗五倍的 219.6323 s 上限。
不比较精度。

### C-012-DOT

诊断 **ALL_EVENT_ALGORITHMS_FAILED**。

- 策略 0 · `compile_or_propagate` · `ZERO_EVENT_DERIVATIVE` · located threshold has zero or numerically unresolved crossing derivative
- 策略 1 · `compile_or_propagate` · `ZERO_EVENT_DERIVATIVE` · located threshold has zero or numerically unresolved crossing derivative
- 策略 2 · `compile_or_propagate` · `ZERO_EVENT_DERIVATIVE` · located threshold has zero or numerically unresolved crossing derivative

不比较。

### C-014-D

诊断 **ALL_EVENT_ALGORITHMS_FAILED**。

- 策略 0 · `event_closure` · `CANDIDATE_LINEAR_RESIDUAL` · candidate point reconstruction exceeds its rounding budget; backward=4.6429494654780235e-09, equation=77, residual=2.3255780187132634e-14, scale=5.0088376709778147e-06
- 策略 1 · `event_closure` · `CANDIDATE_LINEAR_RESIDUAL` · candidate point reconstruction exceeds its rounding budget; backward=0.96825420215038538, equation=55, residual=3.2020146778724039e-06, scale=3.3069979668160323e-06
- 策略 2 · `event_closure` · `CANDIDATE_LINEAR_RESIDUAL` · candidate point reconstruction exceeds its rounding budget; backward=1.1638948010168576e-09, equation=77, residual=5.8297598734863482e-15, scale=5.0088374554066862e-06

不比较。

### C-014-DOT

诊断 **ALL_EVENT_ALGORITHMS_FAILED**。

- 策略 0 · `event_closure` · `CANDIDATE_LINEAR_RESIDUAL` · candidate point reconstruction exceeds its rounding budget; backward=2.8375321004357204e-09, equation=80, residual=1.4239928632611375e-14, scale=5.0184202781088354e-06
- 策略 1 · `event_closure` · `CANDIDATE_LINEAR_RESIDUAL` · candidate point reconstruction exceeds its rounding budget; backward=0.3774317573171343, equation=78, residual=1.8941119486689999e-06, scale=5.0184223027038131e-06
- 策略 2 · `event_closure` · `CANDIDATE_LINEAR_RESIDUAL` · candidate point reconstruction exceeds its rounding budget; backward=6.3512506574481725e-11, equation=80, residual=3.1873243721858118e-16, scale=5.0184200625872101e-06

不比较。

### C-019-D

诊断 **ALL_EVENT_ALGORITHMS_FAILED**。

- 策略 0 · `compile_or_propagate` · `PHYSICAL_CONSTRAINT_VIOLATION` · validated propagated algebraic residual exceeds budget
- 策略 1 · `compile_or_propagate` · `PHYSICAL_CONSTRAINT_VIOLATION` · validated propagated algebraic residual exceeds budget
- 策略 2 · `compile_or_propagate` · `PHYSICAL_CONSTRAINT_VIOLATION` · validated propagated algebraic residual exceeds budget

不比较。

### C-019-DOT

无网表。
