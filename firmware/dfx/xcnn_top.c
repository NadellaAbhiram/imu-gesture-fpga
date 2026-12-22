// ==============================================================
// Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2026.1 (64-bit)
// Tool Version Limit: 2026.06
// Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
// Copyright 2022-2026 Advanced Micro Devices, Inc. All Rights Reserved.
// 
// ==============================================================
/***************************** Include Files *********************************/
#include "xcnn_top.h"

/************************** Function Implementation *************************/
#ifndef __linux__
int XCnn_top_CfgInitialize(XCnn_top *InstancePtr, XCnn_top_Config *ConfigPtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(ConfigPtr != NULL);

    InstancePtr->Control_BaseAddress = ConfigPtr->Control_BaseAddress;
    InstancePtr->IsReady = XIL_COMPONENT_IS_READY;

    return XST_SUCCESS;
}
#endif

void XCnn_top_Start(XCnn_top *InstancePtr) {
    u32 Data;

    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XCnn_top_ReadReg(InstancePtr->Control_BaseAddress, XCNN_TOP_CONTROL_ADDR_AP_CTRL) & 0x80;
    XCnn_top_WriteReg(InstancePtr->Control_BaseAddress, XCNN_TOP_CONTROL_ADDR_AP_CTRL, Data | 0x01);
}

u32 XCnn_top_IsDone(XCnn_top *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XCnn_top_ReadReg(InstancePtr->Control_BaseAddress, XCNN_TOP_CONTROL_ADDR_AP_CTRL);
    return (Data >> 1) & 0x1;
}

u32 XCnn_top_IsIdle(XCnn_top *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XCnn_top_ReadReg(InstancePtr->Control_BaseAddress, XCNN_TOP_CONTROL_ADDR_AP_CTRL);
    return (Data >> 2) & 0x1;
}

u32 XCnn_top_IsReady(XCnn_top *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XCnn_top_ReadReg(InstancePtr->Control_BaseAddress, XCNN_TOP_CONTROL_ADDR_AP_CTRL);
    // check ap_start to see if the pcore is ready for next input
    return !(Data & 0x1);
}

void XCnn_top_EnableAutoRestart(XCnn_top *InstancePtr) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XCnn_top_WriteReg(InstancePtr->Control_BaseAddress, XCNN_TOP_CONTROL_ADDR_AP_CTRL, 0x80);
}

void XCnn_top_DisableAutoRestart(XCnn_top *InstancePtr) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XCnn_top_WriteReg(InstancePtr->Control_BaseAddress, XCNN_TOP_CONTROL_ADDR_AP_CTRL, 0);
}

void XCnn_top_Set_shift1(XCnn_top *InstancePtr, u32 Data) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XCnn_top_WriteReg(InstancePtr->Control_BaseAddress, XCNN_TOP_CONTROL_ADDR_SHIFT1_DATA, Data);
}

u32 XCnn_top_Get_shift1(XCnn_top *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XCnn_top_ReadReg(InstancePtr->Control_BaseAddress, XCNN_TOP_CONTROL_ADDR_SHIFT1_DATA);
    return Data;
}

void XCnn_top_Set_shift2(XCnn_top *InstancePtr, u32 Data) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XCnn_top_WriteReg(InstancePtr->Control_BaseAddress, XCNN_TOP_CONTROL_ADDR_SHIFT2_DATA, Data);
}

u32 XCnn_top_Get_shift2(XCnn_top *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XCnn_top_ReadReg(InstancePtr->Control_BaseAddress, XCNN_TOP_CONTROL_ADDR_SHIFT2_DATA);
    return Data;
}

void XCnn_top_Set_shift3(XCnn_top *InstancePtr, u32 Data) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XCnn_top_WriteReg(InstancePtr->Control_BaseAddress, XCNN_TOP_CONTROL_ADDR_SHIFT3_DATA, Data);
}

u32 XCnn_top_Get_shift3(XCnn_top *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XCnn_top_ReadReg(InstancePtr->Control_BaseAddress, XCNN_TOP_CONTROL_ADDR_SHIFT3_DATA);
    return Data;
}

u32 XCnn_top_Get_pred_r(XCnn_top *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XCnn_top_ReadReg(InstancePtr->Control_BaseAddress, XCNN_TOP_CONTROL_ADDR_PRED_R_DATA);
    return Data;
}

u32 XCnn_top_Get_pred_r_vld(XCnn_top *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XCnn_top_ReadReg(InstancePtr->Control_BaseAddress, XCNN_TOP_CONTROL_ADDR_PRED_R_CTRL);
    return Data & 0x1;
}

u32 XCnn_top_Get_bfc_BaseAddress(XCnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_BFC_BASE);
}

u32 XCnn_top_Get_bfc_HighAddress(XCnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_BFC_HIGH);
}

u32 XCnn_top_Get_bfc_TotalBytes(XCnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (XCNN_TOP_CONTROL_ADDR_BFC_HIGH - XCNN_TOP_CONTROL_ADDR_BFC_BASE + 1);
}

u32 XCnn_top_Get_bfc_BitWidth(XCnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XCNN_TOP_CONTROL_WIDTH_BFC;
}

u32 XCnn_top_Get_bfc_Depth(XCnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XCNN_TOP_CONTROL_DEPTH_BFC;
}

u32 XCnn_top_Write_bfc_Words(XCnn_top *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XCNN_TOP_CONTROL_ADDR_BFC_HIGH - XCNN_TOP_CONTROL_ADDR_BFC_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(int *)(InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_BFC_BASE + (offset + i)*4) = *(data + i);
    }
    return length;
}

u32 XCnn_top_Read_bfc_Words(XCnn_top *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XCNN_TOP_CONTROL_ADDR_BFC_HIGH - XCNN_TOP_CONTROL_ADDR_BFC_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(int *)(InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_BFC_BASE + (offset + i)*4);
    }
    return length;
}

u32 XCnn_top_Write_bfc_Bytes(XCnn_top *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XCNN_TOP_CONTROL_ADDR_BFC_HIGH - XCNN_TOP_CONTROL_ADDR_BFC_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(char *)(InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_BFC_BASE + offset + i) = *(data + i);
    }
    return length;
}

u32 XCnn_top_Read_bfc_Bytes(XCnn_top *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XCNN_TOP_CONTROL_ADDR_BFC_HIGH - XCNN_TOP_CONTROL_ADDR_BFC_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(char *)(InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_BFC_BASE + offset + i);
    }
    return length;
}

u32 XCnn_top_Get_b1_BaseAddress(XCnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_B1_BASE);
}

u32 XCnn_top_Get_b1_HighAddress(XCnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_B1_HIGH);
}

u32 XCnn_top_Get_b1_TotalBytes(XCnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (XCNN_TOP_CONTROL_ADDR_B1_HIGH - XCNN_TOP_CONTROL_ADDR_B1_BASE + 1);
}

u32 XCnn_top_Get_b1_BitWidth(XCnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XCNN_TOP_CONTROL_WIDTH_B1;
}

u32 XCnn_top_Get_b1_Depth(XCnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XCNN_TOP_CONTROL_DEPTH_B1;
}

u32 XCnn_top_Write_b1_Words(XCnn_top *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XCNN_TOP_CONTROL_ADDR_B1_HIGH - XCNN_TOP_CONTROL_ADDR_B1_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(int *)(InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_B1_BASE + (offset + i)*4) = *(data + i);
    }
    return length;
}

u32 XCnn_top_Read_b1_Words(XCnn_top *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XCNN_TOP_CONTROL_ADDR_B1_HIGH - XCNN_TOP_CONTROL_ADDR_B1_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(int *)(InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_B1_BASE + (offset + i)*4);
    }
    return length;
}

u32 XCnn_top_Write_b1_Bytes(XCnn_top *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XCNN_TOP_CONTROL_ADDR_B1_HIGH - XCNN_TOP_CONTROL_ADDR_B1_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(char *)(InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_B1_BASE + offset + i) = *(data + i);
    }
    return length;
}

u32 XCnn_top_Read_b1_Bytes(XCnn_top *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XCNN_TOP_CONTROL_ADDR_B1_HIGH - XCNN_TOP_CONTROL_ADDR_B1_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(char *)(InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_B1_BASE + offset + i);
    }
    return length;
}

u32 XCnn_top_Get_b2_BaseAddress(XCnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_B2_BASE);
}

u32 XCnn_top_Get_b2_HighAddress(XCnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_B2_HIGH);
}

u32 XCnn_top_Get_b2_TotalBytes(XCnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (XCNN_TOP_CONTROL_ADDR_B2_HIGH - XCNN_TOP_CONTROL_ADDR_B2_BASE + 1);
}

u32 XCnn_top_Get_b2_BitWidth(XCnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XCNN_TOP_CONTROL_WIDTH_B2;
}

u32 XCnn_top_Get_b2_Depth(XCnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XCNN_TOP_CONTROL_DEPTH_B2;
}

u32 XCnn_top_Write_b2_Words(XCnn_top *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XCNN_TOP_CONTROL_ADDR_B2_HIGH - XCNN_TOP_CONTROL_ADDR_B2_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(int *)(InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_B2_BASE + (offset + i)*4) = *(data + i);
    }
    return length;
}

u32 XCnn_top_Read_b2_Words(XCnn_top *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XCNN_TOP_CONTROL_ADDR_B2_HIGH - XCNN_TOP_CONTROL_ADDR_B2_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(int *)(InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_B2_BASE + (offset + i)*4);
    }
    return length;
}

u32 XCnn_top_Write_b2_Bytes(XCnn_top *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XCNN_TOP_CONTROL_ADDR_B2_HIGH - XCNN_TOP_CONTROL_ADDR_B2_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(char *)(InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_B2_BASE + offset + i) = *(data + i);
    }
    return length;
}

u32 XCnn_top_Read_b2_Bytes(XCnn_top *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XCNN_TOP_CONTROL_ADDR_B2_HIGH - XCNN_TOP_CONTROL_ADDR_B2_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(char *)(InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_B2_BASE + offset + i);
    }
    return length;
}

u32 XCnn_top_Get_b3_BaseAddress(XCnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_B3_BASE);
}

u32 XCnn_top_Get_b3_HighAddress(XCnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_B3_HIGH);
}

u32 XCnn_top_Get_b3_TotalBytes(XCnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (XCNN_TOP_CONTROL_ADDR_B3_HIGH - XCNN_TOP_CONTROL_ADDR_B3_BASE + 1);
}

u32 XCnn_top_Get_b3_BitWidth(XCnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XCNN_TOP_CONTROL_WIDTH_B3;
}

u32 XCnn_top_Get_b3_Depth(XCnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XCNN_TOP_CONTROL_DEPTH_B3;
}

u32 XCnn_top_Write_b3_Words(XCnn_top *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XCNN_TOP_CONTROL_ADDR_B3_HIGH - XCNN_TOP_CONTROL_ADDR_B3_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(int *)(InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_B3_BASE + (offset + i)*4) = *(data + i);
    }
    return length;
}

u32 XCnn_top_Read_b3_Words(XCnn_top *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XCNN_TOP_CONTROL_ADDR_B3_HIGH - XCNN_TOP_CONTROL_ADDR_B3_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(int *)(InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_B3_BASE + (offset + i)*4);
    }
    return length;
}

u32 XCnn_top_Write_b3_Bytes(XCnn_top *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XCNN_TOP_CONTROL_ADDR_B3_HIGH - XCNN_TOP_CONTROL_ADDR_B3_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(char *)(InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_B3_BASE + offset + i) = *(data + i);
    }
    return length;
}

u32 XCnn_top_Read_b3_Bytes(XCnn_top *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XCNN_TOP_CONTROL_ADDR_B3_HIGH - XCNN_TOP_CONTROL_ADDR_B3_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(char *)(InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_B3_BASE + offset + i);
    }
    return length;
}

u32 XCnn_top_Get_scores_BaseAddress(XCnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_SCORES_BASE);
}

u32 XCnn_top_Get_scores_HighAddress(XCnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_SCORES_HIGH);
}

u32 XCnn_top_Get_scores_TotalBytes(XCnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (XCNN_TOP_CONTROL_ADDR_SCORES_HIGH - XCNN_TOP_CONTROL_ADDR_SCORES_BASE + 1);
}

u32 XCnn_top_Get_scores_BitWidth(XCnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XCNN_TOP_CONTROL_WIDTH_SCORES;
}

u32 XCnn_top_Get_scores_Depth(XCnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XCNN_TOP_CONTROL_DEPTH_SCORES;
}

u32 XCnn_top_Write_scores_Words(XCnn_top *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XCNN_TOP_CONTROL_ADDR_SCORES_HIGH - XCNN_TOP_CONTROL_ADDR_SCORES_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(int *)(InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_SCORES_BASE + (offset + i)*4) = *(data + i);
    }
    return length;
}

u32 XCnn_top_Read_scores_Words(XCnn_top *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XCNN_TOP_CONTROL_ADDR_SCORES_HIGH - XCNN_TOP_CONTROL_ADDR_SCORES_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(int *)(InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_SCORES_BASE + (offset + i)*4);
    }
    return length;
}

u32 XCnn_top_Write_scores_Bytes(XCnn_top *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XCNN_TOP_CONTROL_ADDR_SCORES_HIGH - XCNN_TOP_CONTROL_ADDR_SCORES_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(char *)(InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_SCORES_BASE + offset + i) = *(data + i);
    }
    return length;
}

u32 XCnn_top_Read_scores_Bytes(XCnn_top *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XCNN_TOP_CONTROL_ADDR_SCORES_HIGH - XCNN_TOP_CONTROL_ADDR_SCORES_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(char *)(InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_SCORES_BASE + offset + i);
    }
    return length;
}

u32 XCnn_top_Get_w1_BaseAddress(XCnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_W1_BASE);
}

u32 XCnn_top_Get_w1_HighAddress(XCnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_W1_HIGH);
}

u32 XCnn_top_Get_w1_TotalBytes(XCnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (XCNN_TOP_CONTROL_ADDR_W1_HIGH - XCNN_TOP_CONTROL_ADDR_W1_BASE + 1);
}

u32 XCnn_top_Get_w1_BitWidth(XCnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XCNN_TOP_CONTROL_WIDTH_W1;
}

u32 XCnn_top_Get_w1_Depth(XCnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XCNN_TOP_CONTROL_DEPTH_W1;
}

u32 XCnn_top_Write_w1_Words(XCnn_top *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XCNN_TOP_CONTROL_ADDR_W1_HIGH - XCNN_TOP_CONTROL_ADDR_W1_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(int *)(InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_W1_BASE + (offset + i)*4) = *(data + i);
    }
    return length;
}

u32 XCnn_top_Read_w1_Words(XCnn_top *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XCNN_TOP_CONTROL_ADDR_W1_HIGH - XCNN_TOP_CONTROL_ADDR_W1_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(int *)(InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_W1_BASE + (offset + i)*4);
    }
    return length;
}

u32 XCnn_top_Write_w1_Bytes(XCnn_top *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XCNN_TOP_CONTROL_ADDR_W1_HIGH - XCNN_TOP_CONTROL_ADDR_W1_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(char *)(InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_W1_BASE + offset + i) = *(data + i);
    }
    return length;
}

u32 XCnn_top_Read_w1_Bytes(XCnn_top *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XCNN_TOP_CONTROL_ADDR_W1_HIGH - XCNN_TOP_CONTROL_ADDR_W1_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(char *)(InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_W1_BASE + offset + i);
    }
    return length;
}

u32 XCnn_top_Get_wfc_BaseAddress(XCnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_WFC_BASE);
}

u32 XCnn_top_Get_wfc_HighAddress(XCnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_WFC_HIGH);
}

u32 XCnn_top_Get_wfc_TotalBytes(XCnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (XCNN_TOP_CONTROL_ADDR_WFC_HIGH - XCNN_TOP_CONTROL_ADDR_WFC_BASE + 1);
}

u32 XCnn_top_Get_wfc_BitWidth(XCnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XCNN_TOP_CONTROL_WIDTH_WFC;
}

u32 XCnn_top_Get_wfc_Depth(XCnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XCNN_TOP_CONTROL_DEPTH_WFC;
}

u32 XCnn_top_Write_wfc_Words(XCnn_top *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XCNN_TOP_CONTROL_ADDR_WFC_HIGH - XCNN_TOP_CONTROL_ADDR_WFC_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(int *)(InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_WFC_BASE + (offset + i)*4) = *(data + i);
    }
    return length;
}

u32 XCnn_top_Read_wfc_Words(XCnn_top *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XCNN_TOP_CONTROL_ADDR_WFC_HIGH - XCNN_TOP_CONTROL_ADDR_WFC_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(int *)(InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_WFC_BASE + (offset + i)*4);
    }
    return length;
}

u32 XCnn_top_Write_wfc_Bytes(XCnn_top *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XCNN_TOP_CONTROL_ADDR_WFC_HIGH - XCNN_TOP_CONTROL_ADDR_WFC_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(char *)(InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_WFC_BASE + offset + i) = *(data + i);
    }
    return length;
}

u32 XCnn_top_Read_wfc_Bytes(XCnn_top *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XCNN_TOP_CONTROL_ADDR_WFC_HIGH - XCNN_TOP_CONTROL_ADDR_WFC_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(char *)(InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_WFC_BASE + offset + i);
    }
    return length;
}

u32 XCnn_top_Get_x_BaseAddress(XCnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_X_BASE);
}

u32 XCnn_top_Get_x_HighAddress(XCnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_X_HIGH);
}

u32 XCnn_top_Get_x_TotalBytes(XCnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (XCNN_TOP_CONTROL_ADDR_X_HIGH - XCNN_TOP_CONTROL_ADDR_X_BASE + 1);
}

u32 XCnn_top_Get_x_BitWidth(XCnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XCNN_TOP_CONTROL_WIDTH_X;
}

u32 XCnn_top_Get_x_Depth(XCnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XCNN_TOP_CONTROL_DEPTH_X;
}

u32 XCnn_top_Write_x_Words(XCnn_top *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XCNN_TOP_CONTROL_ADDR_X_HIGH - XCNN_TOP_CONTROL_ADDR_X_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(int *)(InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_X_BASE + (offset + i)*4) = *(data + i);
    }
    return length;
}

u32 XCnn_top_Read_x_Words(XCnn_top *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XCNN_TOP_CONTROL_ADDR_X_HIGH - XCNN_TOP_CONTROL_ADDR_X_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(int *)(InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_X_BASE + (offset + i)*4);
    }
    return length;
}

u32 XCnn_top_Write_x_Bytes(XCnn_top *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XCNN_TOP_CONTROL_ADDR_X_HIGH - XCNN_TOP_CONTROL_ADDR_X_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(char *)(InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_X_BASE + offset + i) = *(data + i);
    }
    return length;
}

u32 XCnn_top_Read_x_Bytes(XCnn_top *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XCNN_TOP_CONTROL_ADDR_X_HIGH - XCNN_TOP_CONTROL_ADDR_X_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(char *)(InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_X_BASE + offset + i);
    }
    return length;
}

u32 XCnn_top_Get_w2_BaseAddress(XCnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_W2_BASE);
}

u32 XCnn_top_Get_w2_HighAddress(XCnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_W2_HIGH);
}

u32 XCnn_top_Get_w2_TotalBytes(XCnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (XCNN_TOP_CONTROL_ADDR_W2_HIGH - XCNN_TOP_CONTROL_ADDR_W2_BASE + 1);
}

u32 XCnn_top_Get_w2_BitWidth(XCnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XCNN_TOP_CONTROL_WIDTH_W2;
}

u32 XCnn_top_Get_w2_Depth(XCnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XCNN_TOP_CONTROL_DEPTH_W2;
}

u32 XCnn_top_Write_w2_Words(XCnn_top *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XCNN_TOP_CONTROL_ADDR_W2_HIGH - XCNN_TOP_CONTROL_ADDR_W2_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(int *)(InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_W2_BASE + (offset + i)*4) = *(data + i);
    }
    return length;
}

u32 XCnn_top_Read_w2_Words(XCnn_top *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XCNN_TOP_CONTROL_ADDR_W2_HIGH - XCNN_TOP_CONTROL_ADDR_W2_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(int *)(InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_W2_BASE + (offset + i)*4);
    }
    return length;
}

u32 XCnn_top_Write_w2_Bytes(XCnn_top *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XCNN_TOP_CONTROL_ADDR_W2_HIGH - XCNN_TOP_CONTROL_ADDR_W2_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(char *)(InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_W2_BASE + offset + i) = *(data + i);
    }
    return length;
}

u32 XCnn_top_Read_w2_Bytes(XCnn_top *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XCNN_TOP_CONTROL_ADDR_W2_HIGH - XCNN_TOP_CONTROL_ADDR_W2_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(char *)(InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_W2_BASE + offset + i);
    }
    return length;
}

u32 XCnn_top_Get_w3_BaseAddress(XCnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_W3_BASE);
}

u32 XCnn_top_Get_w3_HighAddress(XCnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_W3_HIGH);
}

u32 XCnn_top_Get_w3_TotalBytes(XCnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (XCNN_TOP_CONTROL_ADDR_W3_HIGH - XCNN_TOP_CONTROL_ADDR_W3_BASE + 1);
}

u32 XCnn_top_Get_w3_BitWidth(XCnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XCNN_TOP_CONTROL_WIDTH_W3;
}

u32 XCnn_top_Get_w3_Depth(XCnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XCNN_TOP_CONTROL_DEPTH_W3;
}

u32 XCnn_top_Write_w3_Words(XCnn_top *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XCNN_TOP_CONTROL_ADDR_W3_HIGH - XCNN_TOP_CONTROL_ADDR_W3_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(int *)(InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_W3_BASE + (offset + i)*4) = *(data + i);
    }
    return length;
}

u32 XCnn_top_Read_w3_Words(XCnn_top *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XCNN_TOP_CONTROL_ADDR_W3_HIGH - XCNN_TOP_CONTROL_ADDR_W3_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(int *)(InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_W3_BASE + (offset + i)*4);
    }
    return length;
}

u32 XCnn_top_Write_w3_Bytes(XCnn_top *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XCNN_TOP_CONTROL_ADDR_W3_HIGH - XCNN_TOP_CONTROL_ADDR_W3_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(char *)(InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_W3_BASE + offset + i) = *(data + i);
    }
    return length;
}

u32 XCnn_top_Read_w3_Bytes(XCnn_top *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XCNN_TOP_CONTROL_ADDR_W3_HIGH - XCNN_TOP_CONTROL_ADDR_W3_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(char *)(InstancePtr->Control_BaseAddress + XCNN_TOP_CONTROL_ADDR_W3_BASE + offset + i);
    }
    return length;
}

void XCnn_top_InterruptGlobalEnable(XCnn_top *InstancePtr) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XCnn_top_WriteReg(InstancePtr->Control_BaseAddress, XCNN_TOP_CONTROL_ADDR_GIE, 1);
}

void XCnn_top_InterruptGlobalDisable(XCnn_top *InstancePtr) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XCnn_top_WriteReg(InstancePtr->Control_BaseAddress, XCNN_TOP_CONTROL_ADDR_GIE, 0);
}

void XCnn_top_InterruptEnable(XCnn_top *InstancePtr, u32 Mask) {
    u32 Register;

    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Register =  XCnn_top_ReadReg(InstancePtr->Control_BaseAddress, XCNN_TOP_CONTROL_ADDR_IER);
    XCnn_top_WriteReg(InstancePtr->Control_BaseAddress, XCNN_TOP_CONTROL_ADDR_IER, Register | Mask);
}

void XCnn_top_InterruptDisable(XCnn_top *InstancePtr, u32 Mask) {
    u32 Register;

    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Register =  XCnn_top_ReadReg(InstancePtr->Control_BaseAddress, XCNN_TOP_CONTROL_ADDR_IER);
    XCnn_top_WriteReg(InstancePtr->Control_BaseAddress, XCNN_TOP_CONTROL_ADDR_IER, Register & (~Mask));
}

void XCnn_top_InterruptClear(XCnn_top *InstancePtr, u32 Mask) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XCnn_top_WriteReg(InstancePtr->Control_BaseAddress, XCNN_TOP_CONTROL_ADDR_ISR, Mask);
}

u32 XCnn_top_InterruptGetEnabled(XCnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XCnn_top_ReadReg(InstancePtr->Control_BaseAddress, XCNN_TOP_CONTROL_ADDR_IER);
}

u32 XCnn_top_InterruptGetStatus(XCnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XCnn_top_ReadReg(InstancePtr->Control_BaseAddress, XCNN_TOP_CONTROL_ADDR_ISR);
}

