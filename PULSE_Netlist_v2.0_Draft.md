# PULSE 网表格式协议 v2.0 草案

## 1. 范围

PULSE 网表使用 SPICE 风格的元件声明。每条声明以完整实例名开头，随后是位置端子和 `KEY=value` 参数。**同名电气端子连接同一节点，同名信号端子连接同一信号。** 电路元件、接口元件及数控元件均在 `Network` 中声明。

## 2. 文件结构

文件为 UTF-8 Markdown，扩展名为 `.md`，标题为 `# PULSE Netlist v2.0`。分区按下列顺序出现，每个分区最多出现一次。

| 分区 | 内容 |
|---|---|
| `Parameters` | 必需。一个 `pulse` 围栏，包含 `.PARAM` 声明，可以为空。 |
| `Network` | 必需。一个 `pulse` 围栏，包含元件、子电路和可选的参考节点声明。 |
| `Simulation` | 必需。一个 `pulse` 围栏，包含 `.TRAN` 和可选的 `.SAVE`。 |
| `Code` | 有 C 任务时必需。用 `.PROGRAM` 列出 C 源文件，路径可为绝对路径或相对路径。简单控制也可在该分区使用 `c` 围栏内嵌。 |
| `Layout` | 可选。一个 `json` 围栏，记录图形位置和走线。 |

连接由 `Network` 中的端子和信号名称确定。正文和布局用于展示。

## 3. 词法与参数

- 实例名的最长原语前缀决定类型。例如 `C_TASK_CTRL` 是 C 任务，`C_OUT` 是电容。建议采用 `类型_实例名`。
- 原语前缀、选项名、枚举值和分区名不区分大小写。用户名称区分大小写，标识符形式为 `[A-Za-z_][A-Za-z0-9_]*`。同一作用域内实例名唯一，层级引用使用 `/`。
- 位置端子用空白分隔。括号、列表和 `{...}` 内的空格属于容器。行首 `*` 表示整行注释，行首 `+` 表示续行。未知选项和重复选项属于格式错误。
- 电气端子的参考电压为首端减末端，参考电流从首端流向末端。数值采用 SI 基本单位，支持十进制、科学计数及倍率后缀 `T G Meg k m u n p f`。`Meg` 可全小写或全大写，`k` 可写作 `K`。
- `.PARAM NAME=value` 定义冻结参数，元件可用 `{NAME}` 或 `{表达式}` 引用。表达式支持前文参数、括号、一元正负号和 `+ - * /`。时间量可相加减、乘除无量纲数，两个时间量相除得到无量纲比值。

### 3.1 电气参考与隔离

电压优先写成两个节点之间的差值。网表无需指定全局地。节点 `0` 是可用的普通电气节点名，遵守与其他节点相同的作用域和同名连接规则。子电路内部的 `0` 按实例隔离，作为形式端子传入的节点按实例的实参绑定。

彼此隔离的电路可以使用各自的本地回路节点，例如 `PRI_RET` 和 `SEC_RET`。信号连接、互感和参考节点声明均不把这些节点短接在一起。

可在 `Network` 顶层用 `.REF NODE` 指定一个电气连通部分的本地电位基准。每个电气连通部分最多声明一个参考节点。`V(P)` 表示 `P` 相对该部分已声明基准的电压。`V(P,N)` 明确写出两个测量端子，可直接用于浮置电路内部。跨隔离部分的差分电压只有在电路模型定义了两端的相对电位时才有意义。

```pulse
.REF PRI_RET
.REF SEC_RET
V_PRI PRI_BUS PRI_RET DC=400
V_SEC SEC_BUS SEC_RET DC=12
```

## 4. 数据类型

| 类型 | 语义 | 示例 |
|---|---|---|
| **电磁量** | 电气端子连接节点，支路关系同时涉及电压和电流。 | `R` 的两个端子、`SENSOR` 的电压测量端子。 |
| `REAL` | 连续或保持的实数信号。 | 观测值、ADC 结果、DAC 命令。 |
| `BOOL` | 保持的 `0` 或 `1` 电平。 | 比较结果、DOUT 输出、SW 门极。 |
| `TIME` | 有单位的物理时长或时刻，含义由端子确定。 | `DURATION=5us`、`FIRST=0s`、C 任务输出的周期。 |
| `EVENT` | 一次触发。 | 倒计时到期、转换完成、任务开始或结束。 |

**所有时长和时刻共用一种 `TIME` 表示。** 网表直接接受带单位的时间字面量，例如 `5us`、`20ns`、`2ms`，单位可选 `s`、`ms`、`us`、`ns`、`ps`、`fs`、`as`。仿真时长、元件延时和 C 任务通过端口传递的时长含义一致。`TIME` 端口也可通过 `{参数}` 获取时间量，例如 `.PARAM TS=5us`。

网表用裸名称连接端子。元件和连接位置确定类型。每个信号有唯一驱动，可接多个同类型接收端。电气节点可连接多条支路。C_TASK 数据列表允许 `REAL`、`BOOL`、`TIME`，类型可由连接推断。

## 5. 电路元件

`P N` 为有序电气端子。整项外的方括号表示可选项，表和矩阵本身的方括号属于值的写法。

| 元件 | 声明形式 | 本构与初值 |
|---|---|---|
| `R` | `R_ID P N R=value`，或 `R_ID P N IV_TABLE=table [RANGE=mode]` | 线性 R 为正。表点为 `(v,i)`。 |
| `C` | `C_ID P N C=value [IC_V=value]`，也可用 `IC_Q` | 线性 C 为正，`q=C·v`。 |
| `Q` | `Q_ID P N QV_TABLE=table [RANGE=mode] [IC_Q=value]`，也可用 `IC_V` | 直接给出 `(v,q)` 表，电荷单位为库仑。 |
| `L` | `L_ID P N L=value [IC_I=value]`，也可用 `IC_PHI` | 线性 L 为正，`φ=L·i`。 |
| 多绕组 `L` | `L_ID (P1 N1) (P2 N2) ... L_MATRIX=matrix [IC_I=list]`，也可用 `IC_PHI` | `φ=L_MATRIX·i`。矩阵对称正定，绕组按声明顺序从 1 编号，初值向量与绕组数等长。 |
| `PHI` | `PHI_ID P N PHII_TABLE=table [RANGE=mode] [IC_PHI=value]`，也可用 `IC_I` | 直接给出 `(i,φ)` 表，磁链单位为伏秒。 |

I–V、Q–V 和 Φ–I 表至少有两个点，两轴分别严格递增，点间线性插值。`RANGE=ERROR` 为默认值，超范围报错。`RANGE=EXTEND` 使用端部线段外推。电容初始电压与电荷择一，省略时电荷为零。电感初始电流与磁链择一，省略时磁链为零。互感符号以绕组端序为准。

```pulse
Q_OSS D S QV_TABLE=[(0,0),(10,8n),(50,20n)] IC_Q=0
PHI_LOAD P N PHII_TABLE=[(0,0),(10,100u),(20,160u)] IC_PHI=0
```

## 6. 接口元件

| 元件 | 声明形式 | 端子行为 |
|---|---|---|
| `SENSOR` | `SENSOR_ID OUT V P N` 或 `SENSOR_ID OUT I BRANCH [PORT=n]` | 从电气端读取差分电压或参考方向支路电流，输出连续 `REAL`。多绕组支路须指定 `PORT`。 |
| `V / I` | `V_ID P N IN`、`I_ID P N IN`，或以 `DC=value`、`SINE=list`、`EXPR={expression}` 给出源值 | 将 `REAL` 信号或指定波形施加为两端电压或定向支路电流。每个实例选择一种源值形式。 |
| `CMP` | `CMP_ID OUT V P N OP=op THRESHOLD=value`、`CMP_ID OUT I BRANCH [PORT=n] OP=op THRESHOLD=value` 或 `CMP_ID OUT IN OP=op THRESHOLD=value` | 比较电压、电流或 `REAL` 信号，输出 `BOOL`。操作取 `LT`、`LE`、`GT` 或 `GE`。可附 `CHANGED=event [EDGE=direction]`。 |
| `SW` | `SW_ID P N GATE RON=value ROFF=value` | `GATE` 接收 `BOOL`。电平为 `1` 采用 `RON`，为 `0` 采用 `ROFF`。两阻值均须严格为正且有限，`P N` 为电气端子。 |

`SENSOR` 读取物理量，测量端口无负载。`CMP` 的可选边沿事件跟踪输出电平变化，`EDGE` 可取 `RISE`、`FALL` 或 `BOTH`，默认 `BOTH`。源波形 `SINE=[offset,amplitude,frequency,phase]` 表示 `offset + amplitude × sin(2π × frequency × t + phase)`，频率用 Hz，相位用弧度。`EXPR` 接受固定参数、数值信号和 `V(P,N)`、`I(BRANCH)`、`I(BRANCH,n)` 的仿射组合，可用 `IF(gate,a,b)` 按保持电平选择两个仿射分支。

## 7. 数控元件

| 元件 | 声明形式 | 端子类型 |
|---|---|---|
| `TRIG` | `TRIG_ID FIRE [FIRST=time] [START=event DURATION=time_or_signal] [CANCEL=event]` | 启动与取消接 `EVENT`，`DURATION` 接 `TIME`，到期输出 `EVENT`。 |
| `ADC` | `ADC_ID OUT IN START=event [DONE=event] [DELAY=time] [INIT=value] [BITS=n RANGE=list]` | 数据输入输出均为 `REAL`，启动和可选完成为 `EVENT`。 |
| `DAC` | `DAC_ID OUT IN UPDATE=event [DONE=event] [DELAY=time] [INIT=value] [BITS=n RANGE=list]` | 数据输入输出均为 `REAL`，更新和可选完成为 `EVENT`。 |
| `DIN` | `DIN_ID OUT IN [CHANGED=event] [EDGE=direction]` | 数据输入输出均为 `BOOL`，可选边沿输出为 `EVENT`。 |
| `DOUT` | `DOUT_ID OUT IN UPDATE=event [DONE=event] [DELAY=time] [INIT=level]` | 数据输入输出均为 `BOOL`，更新和可选完成为 `EVENT`。 |
| `C_TASK` | `C_TASK_ID PROGRAM=name ENTRY=name RUN=event_or_list INPUTS=list OUTPUTS=list INIT_OUTPUTS=list [PARAMS=list] [EVENTS=list] [DONE=event] [DELAY=time]` | 数据列表可包含 `REAL`、`BOOL` 和 `TIME`。运行、完成和可选业务事件为 `EVENT`。 |

**TRIG** 用 `FIRST` 指定首次到期，或在 `START` 到来时锁存 `DURATION`，到期发出 `FIRE`。启动可替换待到期的请求，取消可撤回它。**ADC** 采样 `REAL` 输入，**DAC** 更新 `REAL` 保持值，**DOUT** 更新 `BOOL` 保持值，三者在输入事件后按 `DELAY` 发布结果和可选完成事件。**DIN** 传递电平并可声明边沿事件。**C_TASK** 按触发读取有序输入列表，通过入口函数更新任务状态、输出数据和所选事件。`INIT_OUTPUTS` 与输出列表等长，`PARAMS` 可选。参数 `DELAY` 默认 `0s`，显式延时和倒计时时长须非负。

ADC 和 DAC 的可选量化由 `BITS=n RANGE=[lo,hi]` 同时给出，`1 ≤ n ≤ 32` 且 `lo < hi`。ADC 将输入限在量程内，映射到 `0 .. 2^n-1` 并四舍五入，半值向较大码值取整。DAC 将该范围内的整数码线性映射回量程。未配置量化时，两者传递实数值。ADC、DAC、DOUT 的 `INIT` 默认 0，初值须符合各自输出的类型和量程。

采样链的连接方式是 **SENSOR 输出 REAL → ADC → C_TASK**，模拟驱动链则是 **C_TASK → DAC 输出 REAL → 受控 V/I**。触发关系用同名 `EVENT` 单独表达。

## 8. 子电路与程序声明

子电路用 `.SUBCKT NAME FORMAL...` 和 `.ENDS NAME` 声明，实例用 `X_ID ACTUAL... NAME`。形式端子按位置绑定到实参，允许电气端子或信号端子，类型由其使用位置确定。内部名称按实例路径隔离。

在 `Code` 区段用 `.PROGRAM name SOURCES=[...]` 声明一个或多个 C 源文件。路径用双引号括起，可为绝对路径或相对路径。相对路径以网表所在目录为基准。

```pulse
.PROGRAM CTRL SOURCES=["control/controller.c","control/limits.c"]
.PROGRAM AUX SOURCES=["/opt/models/aux.c"]
```

简单控制也可写 `.PROGRAM name SOURCE=INLINE`，然后紧跟一个 `c` 围栏。该声明须放在其 `pulse` 围栏的最后一行。每个程序选择一种来源，C_TASK 通过程序名和入口名引用它。

## 9. 仿真配置与输出

- `.TRAN T_END=time SAVE_DT=time` 指定仿真终点和波形输出间隔，两项须为正。仿真起点为 `0s`。
- `.SAVE` 之后按空格列出物理量或信号名。可选 `V(P,N)`、`V(P)`、`I(BRANCH)`、`I(BRANCH,n)`，也可选择具名的 `REAL`、`BOOL`、`TIME` 或 `EVENT` 信号。省略 `.SAVE` 或使用 `.SAVE *` 选择全部已注册通道。空 `.SAVE` 表示空选择。

## 10. 示例 · 采样控制的 RC 电路

网表引用同目录的 `controller.c`。任务入口 `step` 读取样值 `FB` 和阈值参数 `0.6`，输出 BOOL 命令 `CMD`。

~~~~markdown
# PULSE Netlist v2.0

## Parameters

```pulse
.PARAM TS=20us
```

## Network

```pulse
V_IN VIN RET DC=1
SW_CHARGE VIN DRIVE GATE RON=1 ROFF=1G
R_CHARGE DRIVE OUT R=100
R_LOAD OUT RET R=1k
C_OUT OUT RET C=1u IC_V=0

TRIG_CLK TICK FIRST=0s START=TICK DURATION={TS}
SENSOR_OUT VSENSE V OUT RET
ADC_FB FB VSENSE START=TICK DONE=ADC_READY DELAY=1us
C_TASK_CTRL PROGRAM=CTRL ENTRY=step RUN=ADC_READY DONE=TASK_DONE
+ INPUTS=[FB] OUTPUTS=[CMD] INIT_OUTPUTS=[0] PARAMS=[0.6]
DOUT_GATE GATE CMD UPDATE=TASK_DONE INIT=0
```

## Simulation

```pulse
.TRAN T_END=2ms SAVE_DT=1us
.SAVE V(OUT,RET) FB GATE TICK ADC_READY
```

## Code

```pulse
.PROGRAM CTRL SOURCES=["controller.c"]
```
~~~~
