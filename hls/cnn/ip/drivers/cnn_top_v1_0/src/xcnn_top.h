// ==============================================================
// Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2026.1 (64-bit)
// Tool Version Limit: 2026.06
// Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
// Copyright 2022-2026 Advanced Micro Devices, Inc. All Rights Reserved.
// 
// ==============================================================
#ifndef XCNN_TOP_H
#define XCNN_TOP_H

#ifdef __cplusplus
extern "C" {
#endif

/***************************** Include Files *********************************/
#ifndef __linux__
#include "xil_types.h"
#include "xil_assert.h"
#include "xstatus.h"
#include "xil_io.h"
#else
#include <stdint.h>
#include <assert.h>
#include <dirent.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>
#include <stddef.h>
#endif
#include "xcnn_top_hw.h"

/**************************** Type Definitions ******************************/
#ifdef __linux__
typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
#else
typedef struct {
#ifdef SDT
    char *Name;
#else
    u16 DeviceId;
#endif
    u64 Control_BaseAddress;
} XCnn_top_Config;
#endif

typedef struct {
    u64 Control_BaseAddress;
    u32 IsReady;
} XCnn_top;

typedef u32 word_type;

/***************** Macros (Inline Functions) Definitions *********************/
#ifndef __linux__
#define XCnn_top_WriteReg(BaseAddress, RegOffset, Data) \
    Xil_Out32((BaseAddress) + (RegOffset), (u32)(Data))
#define XCnn_top_ReadReg(BaseAddress, RegOffset) \
    Xil_In32((BaseAddress) + (RegOffset))
#else
#define XCnn_top_WriteReg(BaseAddress, RegOffset, Data) \
    *(volatile u32*)((BaseAddress) + (RegOffset)) = (u32)(Data)
#define XCnn_top_ReadReg(BaseAddress, RegOffset) \
    *(volatile u32*)((BaseAddress) + (RegOffset))

#define Xil_AssertVoid(expr)    assert(expr)
#define Xil_AssertNonvoid(expr) assert(expr)

#define XST_SUCCESS             0
#define XST_DEVICE_NOT_FOUND    2
#define XST_OPEN_DEVICE_FAILED  3
#define XIL_COMPONENT_IS_READY  1
#endif

/************************** Function Prototypes *****************************/
#ifndef __linux__
#ifdef SDT
int XCnn_top_Initialize(XCnn_top *InstancePtr, UINTPTR BaseAddress);
XCnn_top_Config* XCnn_top_LookupConfig(UINTPTR BaseAddress);
#else
int XCnn_top_Initialize(XCnn_top *InstancePtr, u16 DeviceId);
XCnn_top_Config* XCnn_top_LookupConfig(u16 DeviceId);
#endif
int XCnn_top_CfgInitialize(XCnn_top *InstancePtr, XCnn_top_Config *ConfigPtr);
#else
int XCnn_top_Initialize(XCnn_top *InstancePtr, const char* InstanceName);
int XCnn_top_Release(XCnn_top *InstancePtr);
#endif

void XCnn_top_Start(XCnn_top *InstancePtr);
u32 XCnn_top_IsDone(XCnn_top *InstancePtr);
u32 XCnn_top_IsIdle(XCnn_top *InstancePtr);
u32 XCnn_top_IsReady(XCnn_top *InstancePtr);
void XCnn_top_EnableAutoRestart(XCnn_top *InstancePtr);
void XCnn_top_DisableAutoRestart(XCnn_top *InstancePtr);

void XCnn_top_Set_shift1(XCnn_top *InstancePtr, u32 Data);
u32 XCnn_top_Get_shift1(XCnn_top *InstancePtr);
void XCnn_top_Set_shift2(XCnn_top *InstancePtr, u32 Data);
u32 XCnn_top_Get_shift2(XCnn_top *InstancePtr);
void XCnn_top_Set_shift3(XCnn_top *InstancePtr, u32 Data);
u32 XCnn_top_Get_shift3(XCnn_top *InstancePtr);
u32 XCnn_top_Get_pred_r(XCnn_top *InstancePtr);
u32 XCnn_top_Get_pred_r_vld(XCnn_top *InstancePtr);
u32 XCnn_top_Get_bfc_BaseAddress(XCnn_top *InstancePtr);
u32 XCnn_top_Get_bfc_HighAddress(XCnn_top *InstancePtr);
u32 XCnn_top_Get_bfc_TotalBytes(XCnn_top *InstancePtr);
u32 XCnn_top_Get_bfc_BitWidth(XCnn_top *InstancePtr);
u32 XCnn_top_Get_bfc_Depth(XCnn_top *InstancePtr);
u32 XCnn_top_Write_bfc_Words(XCnn_top *InstancePtr, int offset, word_type *data, int length);
u32 XCnn_top_Read_bfc_Words(XCnn_top *InstancePtr, int offset, word_type *data, int length);
u32 XCnn_top_Write_bfc_Bytes(XCnn_top *InstancePtr, int offset, char *data, int length);
u32 XCnn_top_Read_bfc_Bytes(XCnn_top *InstancePtr, int offset, char *data, int length);
u32 XCnn_top_Get_b1_BaseAddress(XCnn_top *InstancePtr);
u32 XCnn_top_Get_b1_HighAddress(XCnn_top *InstancePtr);
u32 XCnn_top_Get_b1_TotalBytes(XCnn_top *InstancePtr);
u32 XCnn_top_Get_b1_BitWidth(XCnn_top *InstancePtr);
u32 XCnn_top_Get_b1_Depth(XCnn_top *InstancePtr);
u32 XCnn_top_Write_b1_Words(XCnn_top *InstancePtr, int offset, word_type *data, int length);
u32 XCnn_top_Read_b1_Words(XCnn_top *InstancePtr, int offset, word_type *data, int length);
u32 XCnn_top_Write_b1_Bytes(XCnn_top *InstancePtr, int offset, char *data, int length);
u32 XCnn_top_Read_b1_Bytes(XCnn_top *InstancePtr, int offset, char *data, int length);
u32 XCnn_top_Get_b2_BaseAddress(XCnn_top *InstancePtr);
u32 XCnn_top_Get_b2_HighAddress(XCnn_top *InstancePtr);
u32 XCnn_top_Get_b2_TotalBytes(XCnn_top *InstancePtr);
u32 XCnn_top_Get_b2_BitWidth(XCnn_top *InstancePtr);
u32 XCnn_top_Get_b2_Depth(XCnn_top *InstancePtr);
u32 XCnn_top_Write_b2_Words(XCnn_top *InstancePtr, int offset, word_type *data, int length);
u32 XCnn_top_Read_b2_Words(XCnn_top *InstancePtr, int offset, word_type *data, int length);
u32 XCnn_top_Write_b2_Bytes(XCnn_top *InstancePtr, int offset, char *data, int length);
u32 XCnn_top_Read_b2_Bytes(XCnn_top *InstancePtr, int offset, char *data, int length);
u32 XCnn_top_Get_b3_BaseAddress(XCnn_top *InstancePtr);
u32 XCnn_top_Get_b3_HighAddress(XCnn_top *InstancePtr);
u32 XCnn_top_Get_b3_TotalBytes(XCnn_top *InstancePtr);
u32 XCnn_top_Get_b3_BitWidth(XCnn_top *InstancePtr);
u32 XCnn_top_Get_b3_Depth(XCnn_top *InstancePtr);
u32 XCnn_top_Write_b3_Words(XCnn_top *InstancePtr, int offset, word_type *data, int length);
u32 XCnn_top_Read_b3_Words(XCnn_top *InstancePtr, int offset, word_type *data, int length);
u32 XCnn_top_Write_b3_Bytes(XCnn_top *InstancePtr, int offset, char *data, int length);
u32 XCnn_top_Read_b3_Bytes(XCnn_top *InstancePtr, int offset, char *data, int length);
u32 XCnn_top_Get_scores_BaseAddress(XCnn_top *InstancePtr);
u32 XCnn_top_Get_scores_HighAddress(XCnn_top *InstancePtr);
u32 XCnn_top_Get_scores_TotalBytes(XCnn_top *InstancePtr);
u32 XCnn_top_Get_scores_BitWidth(XCnn_top *InstancePtr);
u32 XCnn_top_Get_scores_Depth(XCnn_top *InstancePtr);
u32 XCnn_top_Write_scores_Words(XCnn_top *InstancePtr, int offset, word_type *data, int length);
u32 XCnn_top_Read_scores_Words(XCnn_top *InstancePtr, int offset, word_type *data, int length);
u32 XCnn_top_Write_scores_Bytes(XCnn_top *InstancePtr, int offset, char *data, int length);
u32 XCnn_top_Read_scores_Bytes(XCnn_top *InstancePtr, int offset, char *data, int length);
u32 XCnn_top_Get_w1_BaseAddress(XCnn_top *InstancePtr);
u32 XCnn_top_Get_w1_HighAddress(XCnn_top *InstancePtr);
u32 XCnn_top_Get_w1_TotalBytes(XCnn_top *InstancePtr);
u32 XCnn_top_Get_w1_BitWidth(XCnn_top *InstancePtr);
u32 XCnn_top_Get_w1_Depth(XCnn_top *InstancePtr);
u32 XCnn_top_Write_w1_Words(XCnn_top *InstancePtr, int offset, word_type *data, int length);
u32 XCnn_top_Read_w1_Words(XCnn_top *InstancePtr, int offset, word_type *data, int length);
u32 XCnn_top_Write_w1_Bytes(XCnn_top *InstancePtr, int offset, char *data, int length);
u32 XCnn_top_Read_w1_Bytes(XCnn_top *InstancePtr, int offset, char *data, int length);
u32 XCnn_top_Get_wfc_BaseAddress(XCnn_top *InstancePtr);
u32 XCnn_top_Get_wfc_HighAddress(XCnn_top *InstancePtr);
u32 XCnn_top_Get_wfc_TotalBytes(XCnn_top *InstancePtr);
u32 XCnn_top_Get_wfc_BitWidth(XCnn_top *InstancePtr);
u32 XCnn_top_Get_wfc_Depth(XCnn_top *InstancePtr);
u32 XCnn_top_Write_wfc_Words(XCnn_top *InstancePtr, int offset, word_type *data, int length);
u32 XCnn_top_Read_wfc_Words(XCnn_top *InstancePtr, int offset, word_type *data, int length);
u32 XCnn_top_Write_wfc_Bytes(XCnn_top *InstancePtr, int offset, char *data, int length);
u32 XCnn_top_Read_wfc_Bytes(XCnn_top *InstancePtr, int offset, char *data, int length);
u32 XCnn_top_Get_x_BaseAddress(XCnn_top *InstancePtr);
u32 XCnn_top_Get_x_HighAddress(XCnn_top *InstancePtr);
u32 XCnn_top_Get_x_TotalBytes(XCnn_top *InstancePtr);
u32 XCnn_top_Get_x_BitWidth(XCnn_top *InstancePtr);
u32 XCnn_top_Get_x_Depth(XCnn_top *InstancePtr);
u32 XCnn_top_Write_x_Words(XCnn_top *InstancePtr, int offset, word_type *data, int length);
u32 XCnn_top_Read_x_Words(XCnn_top *InstancePtr, int offset, word_type *data, int length);
u32 XCnn_top_Write_x_Bytes(XCnn_top *InstancePtr, int offset, char *data, int length);
u32 XCnn_top_Read_x_Bytes(XCnn_top *InstancePtr, int offset, char *data, int length);
u32 XCnn_top_Get_w2_BaseAddress(XCnn_top *InstancePtr);
u32 XCnn_top_Get_w2_HighAddress(XCnn_top *InstancePtr);
u32 XCnn_top_Get_w2_TotalBytes(XCnn_top *InstancePtr);
u32 XCnn_top_Get_w2_BitWidth(XCnn_top *InstancePtr);
u32 XCnn_top_Get_w2_Depth(XCnn_top *InstancePtr);
u32 XCnn_top_Write_w2_Words(XCnn_top *InstancePtr, int offset, word_type *data, int length);
u32 XCnn_top_Read_w2_Words(XCnn_top *InstancePtr, int offset, word_type *data, int length);
u32 XCnn_top_Write_w2_Bytes(XCnn_top *InstancePtr, int offset, char *data, int length);
u32 XCnn_top_Read_w2_Bytes(XCnn_top *InstancePtr, int offset, char *data, int length);
u32 XCnn_top_Get_w3_BaseAddress(XCnn_top *InstancePtr);
u32 XCnn_top_Get_w3_HighAddress(XCnn_top *InstancePtr);
u32 XCnn_top_Get_w3_TotalBytes(XCnn_top *InstancePtr);
u32 XCnn_top_Get_w3_BitWidth(XCnn_top *InstancePtr);
u32 XCnn_top_Get_w3_Depth(XCnn_top *InstancePtr);
u32 XCnn_top_Write_w3_Words(XCnn_top *InstancePtr, int offset, word_type *data, int length);
u32 XCnn_top_Read_w3_Words(XCnn_top *InstancePtr, int offset, word_type *data, int length);
u32 XCnn_top_Write_w3_Bytes(XCnn_top *InstancePtr, int offset, char *data, int length);
u32 XCnn_top_Read_w3_Bytes(XCnn_top *InstancePtr, int offset, char *data, int length);

void XCnn_top_InterruptGlobalEnable(XCnn_top *InstancePtr);
void XCnn_top_InterruptGlobalDisable(XCnn_top *InstancePtr);
void XCnn_top_InterruptEnable(XCnn_top *InstancePtr, u32 Mask);
void XCnn_top_InterruptDisable(XCnn_top *InstancePtr, u32 Mask);
void XCnn_top_InterruptClear(XCnn_top *InstancePtr, u32 Mask);
u32 XCnn_top_InterruptGetEnabled(XCnn_top *InstancePtr);
u32 XCnn_top_InterruptGetStatus(XCnn_top *InstancePtr);

#ifdef __cplusplus
}
#endif

#endif
