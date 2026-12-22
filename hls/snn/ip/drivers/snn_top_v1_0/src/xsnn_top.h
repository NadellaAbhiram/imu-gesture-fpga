// ==============================================================
// Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2026.1 (64-bit)
// Tool Version Limit: 2026.06
// Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
// Copyright 2022-2026 Advanced Micro Devices, Inc. All Rights Reserved.
// 
// ==============================================================
#ifndef XSNN_TOP_H
#define XSNN_TOP_H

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
#include "xsnn_top_hw.h"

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
} XSnn_top_Config;
#endif

typedef struct {
    u64 Control_BaseAddress;
    u32 IsReady;
} XSnn_top;

typedef u32 word_type;

/***************** Macros (Inline Functions) Definitions *********************/
#ifndef __linux__
#define XSnn_top_WriteReg(BaseAddress, RegOffset, Data) \
    Xil_Out32((BaseAddress) + (RegOffset), (u32)(Data))
#define XSnn_top_ReadReg(BaseAddress, RegOffset) \
    Xil_In32((BaseAddress) + (RegOffset))
#else
#define XSnn_top_WriteReg(BaseAddress, RegOffset, Data) \
    *(volatile u32*)((BaseAddress) + (RegOffset)) = (u32)(Data)
#define XSnn_top_ReadReg(BaseAddress, RegOffset) \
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
int XSnn_top_Initialize(XSnn_top *InstancePtr, UINTPTR BaseAddress);
XSnn_top_Config* XSnn_top_LookupConfig(UINTPTR BaseAddress);
#else
int XSnn_top_Initialize(XSnn_top *InstancePtr, u16 DeviceId);
XSnn_top_Config* XSnn_top_LookupConfig(u16 DeviceId);
#endif
int XSnn_top_CfgInitialize(XSnn_top *InstancePtr, XSnn_top_Config *ConfigPtr);
#else
int XSnn_top_Initialize(XSnn_top *InstancePtr, const char* InstanceName);
int XSnn_top_Release(XSnn_top *InstancePtr);
#endif

void XSnn_top_Start(XSnn_top *InstancePtr);
u32 XSnn_top_IsDone(XSnn_top *InstancePtr);
u32 XSnn_top_IsIdle(XSnn_top *InstancePtr);
u32 XSnn_top_IsReady(XSnn_top *InstancePtr);
void XSnn_top_EnableAutoRestart(XSnn_top *InstancePtr);
void XSnn_top_DisableAutoRestart(XSnn_top *InstancePtr);

void XSnn_top_Set_shift1(XSnn_top *InstancePtr, u32 Data);
u32 XSnn_top_Get_shift1(XSnn_top *InstancePtr);
void XSnn_top_Set_th1(XSnn_top *InstancePtr, u32 Data);
u32 XSnn_top_Get_th1(XSnn_top *InstancePtr);
void XSnn_top_Set_shift2(XSnn_top *InstancePtr, u32 Data);
u32 XSnn_top_Get_shift2(XSnn_top *InstancePtr);
void XSnn_top_Set_th2(XSnn_top *InstancePtr, u32 Data);
u32 XSnn_top_Get_th2(XSnn_top *InstancePtr);
void XSnn_top_Set_shift3(XSnn_top *InstancePtr, u32 Data);
u32 XSnn_top_Get_shift3(XSnn_top *InstancePtr);
void XSnn_top_Set_th3(XSnn_top *InstancePtr, u32 Data);
u32 XSnn_top_Get_th3(XSnn_top *InstancePtr);
u32 XSnn_top_Get_pred_r(XSnn_top *InstancePtr);
u32 XSnn_top_Get_pred_r_vld(XSnn_top *InstancePtr);
u32 XSnn_top_Get_bfc_BaseAddress(XSnn_top *InstancePtr);
u32 XSnn_top_Get_bfc_HighAddress(XSnn_top *InstancePtr);
u32 XSnn_top_Get_bfc_TotalBytes(XSnn_top *InstancePtr);
u32 XSnn_top_Get_bfc_BitWidth(XSnn_top *InstancePtr);
u32 XSnn_top_Get_bfc_Depth(XSnn_top *InstancePtr);
u32 XSnn_top_Write_bfc_Words(XSnn_top *InstancePtr, int offset, word_type *data, int length);
u32 XSnn_top_Read_bfc_Words(XSnn_top *InstancePtr, int offset, word_type *data, int length);
u32 XSnn_top_Write_bfc_Bytes(XSnn_top *InstancePtr, int offset, char *data, int length);
u32 XSnn_top_Read_bfc_Bytes(XSnn_top *InstancePtr, int offset, char *data, int length);
u32 XSnn_top_Get_scores_BaseAddress(XSnn_top *InstancePtr);
u32 XSnn_top_Get_scores_HighAddress(XSnn_top *InstancePtr);
u32 XSnn_top_Get_scores_TotalBytes(XSnn_top *InstancePtr);
u32 XSnn_top_Get_scores_BitWidth(XSnn_top *InstancePtr);
u32 XSnn_top_Get_scores_Depth(XSnn_top *InstancePtr);
u32 XSnn_top_Write_scores_Words(XSnn_top *InstancePtr, int offset, word_type *data, int length);
u32 XSnn_top_Read_scores_Words(XSnn_top *InstancePtr, int offset, word_type *data, int length);
u32 XSnn_top_Write_scores_Bytes(XSnn_top *InstancePtr, int offset, char *data, int length);
u32 XSnn_top_Read_scores_Bytes(XSnn_top *InstancePtr, int offset, char *data, int length);
u32 XSnn_top_Get_b1_BaseAddress(XSnn_top *InstancePtr);
u32 XSnn_top_Get_b1_HighAddress(XSnn_top *InstancePtr);
u32 XSnn_top_Get_b1_TotalBytes(XSnn_top *InstancePtr);
u32 XSnn_top_Get_b1_BitWidth(XSnn_top *InstancePtr);
u32 XSnn_top_Get_b1_Depth(XSnn_top *InstancePtr);
u32 XSnn_top_Write_b1_Words(XSnn_top *InstancePtr, int offset, word_type *data, int length);
u32 XSnn_top_Read_b1_Words(XSnn_top *InstancePtr, int offset, word_type *data, int length);
u32 XSnn_top_Write_b1_Bytes(XSnn_top *InstancePtr, int offset, char *data, int length);
u32 XSnn_top_Read_b1_Bytes(XSnn_top *InstancePtr, int offset, char *data, int length);
u32 XSnn_top_Get_b2_BaseAddress(XSnn_top *InstancePtr);
u32 XSnn_top_Get_b2_HighAddress(XSnn_top *InstancePtr);
u32 XSnn_top_Get_b2_TotalBytes(XSnn_top *InstancePtr);
u32 XSnn_top_Get_b2_BitWidth(XSnn_top *InstancePtr);
u32 XSnn_top_Get_b2_Depth(XSnn_top *InstancePtr);
u32 XSnn_top_Write_b2_Words(XSnn_top *InstancePtr, int offset, word_type *data, int length);
u32 XSnn_top_Read_b2_Words(XSnn_top *InstancePtr, int offset, word_type *data, int length);
u32 XSnn_top_Write_b2_Bytes(XSnn_top *InstancePtr, int offset, char *data, int length);
u32 XSnn_top_Read_b2_Bytes(XSnn_top *InstancePtr, int offset, char *data, int length);
u32 XSnn_top_Get_b3_BaseAddress(XSnn_top *InstancePtr);
u32 XSnn_top_Get_b3_HighAddress(XSnn_top *InstancePtr);
u32 XSnn_top_Get_b3_TotalBytes(XSnn_top *InstancePtr);
u32 XSnn_top_Get_b3_BitWidth(XSnn_top *InstancePtr);
u32 XSnn_top_Get_b3_Depth(XSnn_top *InstancePtr);
u32 XSnn_top_Write_b3_Words(XSnn_top *InstancePtr, int offset, word_type *data, int length);
u32 XSnn_top_Read_b3_Words(XSnn_top *InstancePtr, int offset, word_type *data, int length);
u32 XSnn_top_Write_b3_Bytes(XSnn_top *InstancePtr, int offset, char *data, int length);
u32 XSnn_top_Read_b3_Bytes(XSnn_top *InstancePtr, int offset, char *data, int length);
u32 XSnn_top_Get_spikes_BaseAddress(XSnn_top *InstancePtr);
u32 XSnn_top_Get_spikes_HighAddress(XSnn_top *InstancePtr);
u32 XSnn_top_Get_spikes_TotalBytes(XSnn_top *InstancePtr);
u32 XSnn_top_Get_spikes_BitWidth(XSnn_top *InstancePtr);
u32 XSnn_top_Get_spikes_Depth(XSnn_top *InstancePtr);
u32 XSnn_top_Write_spikes_Words(XSnn_top *InstancePtr, int offset, word_type *data, int length);
u32 XSnn_top_Read_spikes_Words(XSnn_top *InstancePtr, int offset, word_type *data, int length);
u32 XSnn_top_Write_spikes_Bytes(XSnn_top *InstancePtr, int offset, char *data, int length);
u32 XSnn_top_Read_spikes_Bytes(XSnn_top *InstancePtr, int offset, char *data, int length);
u32 XSnn_top_Get_wfc_BaseAddress(XSnn_top *InstancePtr);
u32 XSnn_top_Get_wfc_HighAddress(XSnn_top *InstancePtr);
u32 XSnn_top_Get_wfc_TotalBytes(XSnn_top *InstancePtr);
u32 XSnn_top_Get_wfc_BitWidth(XSnn_top *InstancePtr);
u32 XSnn_top_Get_wfc_Depth(XSnn_top *InstancePtr);
u32 XSnn_top_Write_wfc_Words(XSnn_top *InstancePtr, int offset, word_type *data, int length);
u32 XSnn_top_Read_wfc_Words(XSnn_top *InstancePtr, int offset, word_type *data, int length);
u32 XSnn_top_Write_wfc_Bytes(XSnn_top *InstancePtr, int offset, char *data, int length);
u32 XSnn_top_Read_wfc_Bytes(XSnn_top *InstancePtr, int offset, char *data, int length);
u32 XSnn_top_Get_x_BaseAddress(XSnn_top *InstancePtr);
u32 XSnn_top_Get_x_HighAddress(XSnn_top *InstancePtr);
u32 XSnn_top_Get_x_TotalBytes(XSnn_top *InstancePtr);
u32 XSnn_top_Get_x_BitWidth(XSnn_top *InstancePtr);
u32 XSnn_top_Get_x_Depth(XSnn_top *InstancePtr);
u32 XSnn_top_Write_x_Words(XSnn_top *InstancePtr, int offset, word_type *data, int length);
u32 XSnn_top_Read_x_Words(XSnn_top *InstancePtr, int offset, word_type *data, int length);
u32 XSnn_top_Write_x_Bytes(XSnn_top *InstancePtr, int offset, char *data, int length);
u32 XSnn_top_Read_x_Bytes(XSnn_top *InstancePtr, int offset, char *data, int length);
u32 XSnn_top_Get_w1_BaseAddress(XSnn_top *InstancePtr);
u32 XSnn_top_Get_w1_HighAddress(XSnn_top *InstancePtr);
u32 XSnn_top_Get_w1_TotalBytes(XSnn_top *InstancePtr);
u32 XSnn_top_Get_w1_BitWidth(XSnn_top *InstancePtr);
u32 XSnn_top_Get_w1_Depth(XSnn_top *InstancePtr);
u32 XSnn_top_Write_w1_Words(XSnn_top *InstancePtr, int offset, word_type *data, int length);
u32 XSnn_top_Read_w1_Words(XSnn_top *InstancePtr, int offset, word_type *data, int length);
u32 XSnn_top_Write_w1_Bytes(XSnn_top *InstancePtr, int offset, char *data, int length);
u32 XSnn_top_Read_w1_Bytes(XSnn_top *InstancePtr, int offset, char *data, int length);
u32 XSnn_top_Get_w2_BaseAddress(XSnn_top *InstancePtr);
u32 XSnn_top_Get_w2_HighAddress(XSnn_top *InstancePtr);
u32 XSnn_top_Get_w2_TotalBytes(XSnn_top *InstancePtr);
u32 XSnn_top_Get_w2_BitWidth(XSnn_top *InstancePtr);
u32 XSnn_top_Get_w2_Depth(XSnn_top *InstancePtr);
u32 XSnn_top_Write_w2_Words(XSnn_top *InstancePtr, int offset, word_type *data, int length);
u32 XSnn_top_Read_w2_Words(XSnn_top *InstancePtr, int offset, word_type *data, int length);
u32 XSnn_top_Write_w2_Bytes(XSnn_top *InstancePtr, int offset, char *data, int length);
u32 XSnn_top_Read_w2_Bytes(XSnn_top *InstancePtr, int offset, char *data, int length);
u32 XSnn_top_Get_w3_BaseAddress(XSnn_top *InstancePtr);
u32 XSnn_top_Get_w3_HighAddress(XSnn_top *InstancePtr);
u32 XSnn_top_Get_w3_TotalBytes(XSnn_top *InstancePtr);
u32 XSnn_top_Get_w3_BitWidth(XSnn_top *InstancePtr);
u32 XSnn_top_Get_w3_Depth(XSnn_top *InstancePtr);
u32 XSnn_top_Write_w3_Words(XSnn_top *InstancePtr, int offset, word_type *data, int length);
u32 XSnn_top_Read_w3_Words(XSnn_top *InstancePtr, int offset, word_type *data, int length);
u32 XSnn_top_Write_w3_Bytes(XSnn_top *InstancePtr, int offset, char *data, int length);
u32 XSnn_top_Read_w3_Bytes(XSnn_top *InstancePtr, int offset, char *data, int length);

void XSnn_top_InterruptGlobalEnable(XSnn_top *InstancePtr);
void XSnn_top_InterruptGlobalDisable(XSnn_top *InstancePtr);
void XSnn_top_InterruptEnable(XSnn_top *InstancePtr, u32 Mask);
void XSnn_top_InterruptDisable(XSnn_top *InstancePtr, u32 Mask);
void XSnn_top_InterruptClear(XSnn_top *InstancePtr, u32 Mask);
u32 XSnn_top_InterruptGetEnabled(XSnn_top *InstancePtr);
u32 XSnn_top_InterruptGetStatus(XSnn_top *InstancePtr);

#ifdef __cplusplus
}
#endif

#endif
