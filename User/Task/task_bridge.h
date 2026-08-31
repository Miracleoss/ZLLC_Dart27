#ifndef TASK_BRIDGE_H
#define TASK_BRIDGE_H

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 任务桥接层
 *
 * 提供 C 风格的对外接口，供主程序调用以初始化与运行飞控任务。
 * 通过 extern "C" 保证 C/C++ 混合编译时的符号兼容性。
 */

/// 任务初始化
void Task_Init(void);

/// 任务主循环（周期调用）
void Task_Loop(void);

#ifdef __cplusplus
}
#endif

#endif /* TASK_BRIDGE_H */
