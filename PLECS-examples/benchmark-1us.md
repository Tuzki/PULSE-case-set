# PLECS Examples 基准测试（Radau，最大步长 1 µs）

**63 个模型全部跑到 100 ms**，累计仿真时长 6.30 s，计算耗时 **1,809.028 s**，同名 CSV 合计 **883.75 MB**。耗时最长的是 HVDC 模型，用时 1,513.450 s（约 25.2 分钟）。

## 统一配置与计时方法

- Windows 上使用 PLECS Standalone 4.8.2，连续状态空间、Radau 刚性变步长，最大步长 1 µs，RelTol 为 1e-5，AbsTol 和 InitStep 自动，Refine 为 1，过零步长 1 ns。全桥串联谐振模型的导通阈值调整为 0 V，其余模型保留原值。本轮包含孤岛微电网和 HVDC。
- 从 0 到 100 ms 每隔 1 µs 采样，各文件含 100,001 行数据。前 7 个成功导出的模型直接运行到 100 ms。为避免部分原生输出遗漏末点，其余导出调用将终止时间延后 1 ps，模型文件仍设为 100 ms。CSV 最后一个采样点均为 100 ms，无外推补点。
- 串行单次计时，从调用 plecs.simulate 到返回，包含 PLECS 原生 CSV 写入。加载模型、合并各观测端口文件和回读校验不计时。仅累计成功的基准运行。1 MB = 1,000,000 字节。
- 沿用上一轮观测通道，时间列不计入通道数。逐份核对表头、通道数、全部时间点和信号有限性。全零通道单列提示。完成仅表示仿真和数据完整，不能据此判定稳态或波形精度。缺少独立长时仿真数据，未估算 2% 稳态时间。

## 逐案结果

| 模型 | 状态 | 仿真终点 (ms) | 通道数 | CSV 大小 (MB) | 计算耗时 (s) |
|---|---|---:|---:|---:|---:|
| [algebraic_component](./algebraic_component.plecs) | 完成 | 100 | 3 | [6.54](./algebraic_component.csv) | 3.936 |
| [bridgeless_boost_pfc_converter](./bridgeless_boost_pfc_converter.plecs) | 完成 | 100 | 4 | [8.13](./bridgeless_boost_pfc_converter.csv) | 2.156 |
| [buck_boost_converters](./buck_boost_converters.plecs) | 完成 | 100 | 4 | [9.60](./buck_boost_converters.csv) | 1.418 |
| [buck_converter_bcm](./buck_converter_bcm.plecs) | 完成 | 100 | 7 | [10.08](./buck_converter_bcm.csv) | 3.192 |
| [buck_converter_with_analysis_tools](./buck_converter_with_analysis_tools.plecs) | 完成 | 100 | 5 | [11.54](./buck_converter_with_analysis_tools.csv) | 2.494 |
| [buck_converter_with_cascaded_controls](./buck_converter_with_cascaded_controls.plecs) | 完成 | 100 | 3 | [5.89](./buck_converter_with_cascaded_controls.csv) | 1.977 |
| [buck_converter_with_digital_controls](./buck_converter_with_digital_controls.plecs) | 完成 | 100 | 3 | [7.85](./buck_converter_with_digital_controls.csv) | 1.694 |
| [buck_converter_with_loop_gain_analysis](./buck_converter_with_loop_gain_analysis.plecs) | 完成 | 100 | 3 | [7.76](./buck_converter_with_loop_gain_analysis.csv) | 1.962 |
| [buck_converter_with_parameter_sweep](./buck_converter_with_parameter_sweep.plecs) | 完成 | 100 | 2 | [5.88](./buck_converter_with_parameter_sweep.csv) | 1.019 |
| [buck_converter_with_peak_current_control](./buck_converter_with_peak_current_control.plecs) | 完成 | 100 | 2 | [5.82](./buck_converter_with_peak_current_control.csv) | 1.306 |
| [buck_converter_with_stray_igbt_tail_current](./buck_converter_with_stray_igbt_tail_current.plecs) | 完成 | 100 | 5 | [11.16](./buck_converter_with_stray_igbt_tail_current.csv) | 2.043 |
| [buck_converter_with_voltage_controls](./buck_converter_with_voltage_controls.plecs) | 完成 | 100 | 3 | [6.08](./buck_converter_with_voltage_controls.csv) | 1.887 |
| [cascaded_multilevel_inverter](./cascaded_multilevel_inverter.plecs) | 完成 | 100 | 9 | [14.86](./cascaded_multilevel_inverter.csv) | 5.257 |
| [cuk_converter](./cuk_converter.plecs) | 完成 | 100 | 4 | [9.66](./cuk_converter.csv) | 1.324 |
| [cycloconverter](./cycloconverter.plecs) | 完成 | 100 | 10 | [18.20](./cycloconverter.csv) | 19.858 |
| [diode_rectifier](./diode_rectifier.plecs) | 完成 | 100 | 4 | [9.58](./diode_rectifier.csv) | 2.013 |
| [diode_rectifier_fixed_step](./diode_rectifier_fixed_step.plecs) | 完成 | 100 | 4 | [6.00](./diode_rectifier_fixed_step.csv) | 1.305 |
| [diode_rectifier_with_pfc](./diode_rectifier_with_pfc.plecs) | 完成 | 100 | 4 | [9.42](./diode_rectifier_with_pfc.csv) | 2.088 |
| [flyback_converter](./flyback_converter.plecs) | 完成 | 100 | 1 | [3.81](./flyback_converter.csv) | 1.135 |
| [flyback_converter_with_analog_controls](./flyback_converter_with_analog_controls.plecs) | 完成 | 100 | 3 | [7.68](./flyback_converter_with_analog_controls.csv) | 1.330 |
| [flying_capacitor_dcdc_converter](./flying_capacitor_dcdc_converter.plecs) | 完成 | 100 | 7 | [14.71](./flying_capacitor_dcdc_converter.csv) | 3.119 |
| [flying_capacitor_single_phase_inverter](./flying_capacitor_single_phase_inverter.plecs) | 完成 | 100 | 6 | [12.44](./flying_capacitor_single_phase_inverter.csv) | 3.472 |
| [forward_converter](./forward_converter.plecs) | 完成 | 100 | 5 | [7.64](./forward_converter.csv) | 1.639 |
| [frequency_response_of_passive_circuit](./frequency_response_of_passive_circuit.plecs) | 完成，全恒定，含全零 | 100 | 1 | [2.12](./frequency_response_of_passive_circuit.csv) | 0.522 |
| [h_bridge_inverter_circuit](./h_bridge_inverter_circuit.plecs) | 完成 | 100 | 4 | [5.99](./h_bridge_inverter_circuit.csv) | 1.493 |
| [half_bridge_llc_converter_with_analysis_tools](./half_bridge_llc_converter_with_analysis_tools.plecs) | 完成 | 100 | 4 | [9.67](./half_bridge_llc_converter_with_analysis_tools.csv) | 7.909 |
| [hvdc_transmission_system_with_mmcs](./hvdc_transmission_system_with_mmcs.plecs) | 完成 | 100 | 45 | [87.26](./hvdc_transmission_system_with_mmcs.csv) | 1513.450 |
| [inverter_with_cscript_based_modulator](./inverter_with_cscript_based_modulator.plecs) | 完成 | 100 | 4 | [6.61](./inverter_with_cscript_based_modulator.csv) | 2.138 |
| [low_pass_filter_circuits](./low_pass_filter_circuits.plecs) | 完成 | 100 | 4 | [6.26](./low_pass_filter_circuits.csv) | 1.295 |
| [microgrid_in_island_operation](./microgrid_in_island_operation.plecs) | 完成，含全零 | 100 | 34 | [58.23](./microgrid_in_island_operation.csv) | 31.076 |
| [multiphase_synchronous_buck_converter](./multiphase_synchronous_buck_converter.plecs) | 完成 | 100 | 4 | [9.67](./multiphase_synchronous_buck_converter.csv) | 9.232 |
| [npc_converter](./npc_converter.plecs) | 完成 | 100 | 12 | [20.00](./npc_converter.csv) | 9.776 |
| [operational_amplifier_circuits](./operational_amplifier_circuits.plecs) | 完成 | 100 | 6 | [12.23](./operational_amplifier_circuits.csv) | 1.898 |
| [resonant_full_bridge_slr_converter](./resonant_full_bridge_slr_converter.plecs) | 完成（阈值 0 V） | 100 | 8 | [14.46](./resonant_full_bridge_slr_converter.csv) | 3.043 |
| [resonant_half_bridge_slr_converter](./resonant_half_bridge_slr_converter.plecs) | 完成 | 100 | 8 | [13.20](./resonant_half_bridge_slr_converter.csv) | 2.272 |
| [series_capacitor_buck_converter](./series_capacitor_buck_converter.plecs) | 完成 | 100 | 9 | [15.32](./series_capacitor_buck_converter.csv) | 11.897 |
| [single_ended_primary_inductance_converter](./single_ended_primary_inductance_converter.plecs) | 完成 | 100 | 5 | [11.41](./single_ended_primary_inductance_converter.csv) | 2.038 |
| [single_phase_active_filter](./single_phase_active_filter.plecs) | 完成，含全零 | 100 | 11 | [18.64](./single_phase_active_filter.csv) | 8.945 |
| [single_phase_pv_inverter](./single_phase_pv_inverter.plecs) | 完成 | 100 | 6 | [13.57](./single_phase_pv_inverter.csv) | 4.377 |
| [single_phase_pv_inverter_with_partial_shading](./single_phase_pv_inverter_with_partial_shading.plecs) | 完成，含全零 | 100 | 4 | [4.84](./single_phase_pv_inverter_with_partial_shading.csv) | 4.660 |
| [space_vector_control_of_a_boost_system](./space_vector_control_of_a_boost_system.plecs) | 完成 | 100 | 15 | [24.60](./space_vector_control_of_a_boost_system.csv) | 6.193 |
| [standalone__boost_converter](./standalone__boost_converter.plecs) | 完成 | 100 | 2 | [5.69](./standalone__boost_converter.csv) | 1.098 |
| [statcom_cascaded_h_bridge_converter](./statcom_cascaded_h_bridge_converter.plecs) | 完成 | 100 | 25 | [50.70](./statcom_cascaded_h_bridge_converter.csv) | 49.092 |
| [state_space_matrices](./state_space_matrices.plecs) | 完成 | 100 | 3 | [7.77](./state_space_matrices.csv) | 1.685 |
| [swiss_rectifier_with_digital_controller](./swiss_rectifier_with_digital_controller.plecs) | 完成 | 100 | 8 | [17.55](./swiss_rectifier_with_digital_controller.csv) | 4.769 |
| [synchronous_buck_converter](./synchronous_buck_converter.plecs) | 完成 | 100 | 4 | [6.12](./synchronous_buck_converter.csv) | 3.694 |
| [three_level_boost_pfc_converter](./three_level_boost_pfc_converter.plecs) | 完成 | 100 | 8 | [12.02](./three_level_boost_pfc_converter.csv) | 6.131 |
| [three_phase_diode_bridge_rectifier](./three_phase_diode_bridge_rectifier.plecs) | 完成 | 100 | 4 | [8.51](./three_phase_diode_bridge_rectifier.csv) | 1.321 |
| [three_phase_voltage_source_inverter](./three_phase_voltage_source_inverter.plecs) | 完成 | 100 | 10 | [20.93](./three_phase_voltage_source_inverter.csv) | 3.983 |
| [thyristor_chopper_circuit](./thyristor_chopper_circuit.plecs) | 完成 | 100 | 4 | [6.85](./thyristor_chopper_circuit.csv) | 1.469 |
| [thyristor_converter_2_pulse](./thyristor_converter_2_pulse.plecs) | 完成 | 100 | 2 | [5.51](./thyristor_converter_2_pulse.csv) | 1.301 |
| [thyristor_converter_6_pulse](./thyristor_converter_6_pulse.plecs) | 完成 | 100 | 4 | [7.73](./thyristor_converter_6_pulse.csv) | 3.720 |
| [totem_pole_bridgeless_boost_pfc_converter](./totem_pole_bridgeless_boost_pfc_converter.plecs) | 完成 | 100 | 4 | [8.27](./totem_pole_bridgeless_boost_pfc_converter.csv) | 1.913 |
| [two_stage_led_driver](./two_stage_led_driver.plecs) | 完成 | 100 | 6 | [13.16](./two_stage_led_driver.csv) | 6.011 |
| [type2_and_type3_compensator_analysis_for_power_supplies](./type2_and_type3_compensator_analysis_for_power_supplies.plecs) | 完成 | 100 | 5 | [11.41](./type2_and_type3_compensator_analysis_for_power_supplies.csv) | 2.991 |
| [vector_circuit](./vector_circuit.plecs) | 完成，全恒定 | 100 | 3 | [2.52](./vector_circuit.csv) | 0.624 |
| [vectorization](./vectorization.plecs) | 完成，全恒定 | 100 | 30 | [53.12](./vectorization.csv) | 4.703 |
| [vectorization_explanation](./vectorization_explanation.plecs) | 完成 | 100 | 6 | [14.72](./vectorization_explanation.csv) | 1.735 |
| [vienna_rectifier_with_hysteresis_controller](./vienna_rectifier_with_hysteresis_controller.plecs) | 完成 | 100 | 8 | [17.20](./vienna_rectifier_with_hysteresis_controller.csv) | 4.120 |
| [voltage_source_inverter](./voltage_source_inverter.plecs) | 完成 | 100 | 8 | [10.80](./voltage_source_inverter.csv) | 3.817 |
| [voltage_source_inverter_with_pre_charge](./voltage_source_inverter_with_pre_charge.plecs) | 完成 | 100 | 8 | [11.32](./voltage_source_inverter_with_pre_charge.csv) | 3.904 |
| [watkins_johnson_converter](./watkins_johnson_converter.plecs) | 完成 | 100 | 3 | [5.94](./watkins_johnson_converter.csv) | 1.123 |
| [z_source_inverter](./z_source_inverter.plecs) | 完成，含全零 | 100 | 28 | [41.53](./z_source_inverter.csv) | 9.987 |
| **合计** | **63/63 完成** | **6,300** | **468** | **883.75** | **1,809.028** |

## HVDC 仿真结果

[HVDC 模型](./hvdc_transmission_system_with_mmcs.plecs)保留每臂 38 个子模块，仿真窗口从原例的 300 ms 缩短到与其余案例一致的 100 ms，覆盖 5 个 50 Hz 工频周期。[导出的 CSV](./hvdc_transmission_system_with_mmcs.csv) 含 Electrical 示波器 4 个端口的 45 路信号，共 100,001 个采样点。末点为 100 ms，所有信号值均有限，无全零通道。

## 全桥串联谐振模型复测

[全桥串联谐振模型](./resonant_full_bridge_slr_converter.plecs)在原导通阈值 1e-4 V 下换相时，Cs1 和 Cs2 的电压出现不连续。仅将模型的 TurnOnThreshold 改为 0 V 后重新运行，仿真正常到达 100 ms。

[本次 CSV](./resonant_full_bridge_slr_converter.csv) 含 8 个信号通道、100,001 个采样点，所有信号值有限，各通道绝对峰值均大于零。文件与先前零阈值诊断波形逐字节一致。该模型仅计入调整阈值后的成功运行。

## 波形检查

以下 3 个模型的所有观测通道在本次采样点上均为常数。`frequency_response_of_passive_circuit`、`vector_circuit`、`vectorization`。

5 个模型共含 8 路全零信号。

- frequency_response_of_passive_circuit 的全零信号为 `Response:1[1] Vm1:Measured voltage`。
- microgrid_in_island_operation 的两路使能信号 `enable:1[1] Step` 和 `enable1:1[1] Step1` 分别在 1 s、10 s 动作。100 ms 启动窗口内两路均为零，符合预期。该窗口未覆盖下垂控制和上层控制投入后的响应。
- single_phase_active_filter 的全零信号为 `Power:3[1] Moving  Average`、`Voltage & \nCurrent:6[1] i_Inj:Measured current`。
- single_phase_pv_inverter_with_partial_shading 的全零信号为 `Grid:2[1] GridSource:Source current`、`Grid:3[1] GridSource:Source power`。
- z_source_inverter 的全零信号为 `iabc,idq:2[4] iq reference:Output`。
