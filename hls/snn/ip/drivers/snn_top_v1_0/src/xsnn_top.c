// ==============================================================
// Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2026.1 (64-bit)
// Tool Version Limit: 2026.06
// Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
// Copyright 2022-2026 Advanced Micro Devices, Inc. All Rights Reserved.
// 
// ==============================================================
/***************************** Include Files *********************************/
#include "xsnn_top.h"

/************************** Function Implementation *************************/
#ifndef __linux__
int XSnn_top_CfgInitialize(XSnn_top *InstancePtr, XSnn_top_Config *ConfigPtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(ConfigPtr != NULL);

    InstancePtr->Control_BaseAddress = ConfigPtr->Control_BaseAddress;
    InstancePtr->IsReady = XIL_COMPONENT_IS_READY;

    return XST_SUCCESS;
}
#endif

void XSnn_top_Start(XSnn_top *InstancePtr) {
    u32 Data;

    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XSnn_top_ReadReg(InstancePtr->Control_BaseAddress, XSNN_TOP_CONTROL_ADDR_AP_CTRL) & 0x80;
    XSnn_top_WriteReg(InstancePtr->Control_BaseAddress, XSNN_TOP_CONTROL_ADDR_AP_CTRL, Data | 0x01);
}

u32 XSnn_top_IsDone(XSnn_top *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XSnn_top_ReadReg(InstancePtr->Control_BaseAddress, XSNN_TOP_CONTROL_ADDR_AP_CTRL);
    return (Data >> 1) & 0x1;
}

u32 XSnn_top_IsIdle(XSnn_top *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XSnn_top_ReadReg(InstancePtr->Control_BaseAddress, XSNN_TOP_CONTROL_ADDR_AP_CTRL);
    return (Data >> 2) & 0x1;
}

u32 XSnn_top_IsReady(XSnn_top *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XSnn_top_ReadReg(InstancePtr->Control_BaseAddress, XSNN_TOP_CONTROL_ADDR_AP_CTRL);
    // check ap_start to see if the pcore is ready for next input
    return !(Data & 0x1);
}

void XSnn_top_EnableAutoRestart(XSnn_top *InstancePtr) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XSnn_top_WriteReg(InstancePtr->Control_BaseAddress, XSNN_TOP_CONTROL_ADDR_AP_CTRL, 0x80);
}

void XSnn_top_DisableAutoRestart(XSnn_top *InstancePtr) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XSnn_top_WriteReg(InstancePtr->Control_BaseAddress, XSNN_TOP_CONTROL_ADDR_AP_CTRL, 0);
}

void XSnn_top_Set_shift1(XSnn_top *InstancePtr, u32 Data) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XSnn_top_WriteReg(InstancePtr->Control_BaseAddress, XSNN_TOP_CONTROL_ADDR_SHIFT1_DATA, Data);
}

u32 XSnn_top_Get_shift1(XSnn_top *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XSnn_top_ReadReg(InstancePtr->Control_BaseAddress, XSNN_TOP_CONTROL_ADDR_SHIFT1_DATA);
    return Data;
}

void XSnn_top_Set_th1(XSnn_top *InstancePtr, u32 Data) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XSnn_top_WriteReg(InstancePtr->Control_BaseAddress, XSNN_TOP_CONTROL_ADDR_TH1_DATA, Data);
}

u32 XSnn_top_Get_th1(XSnn_top *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XSnn_top_ReadReg(InstancePtr->Control_BaseAddress, XSNN_TOP_CONTROL_ADDR_TH1_DATA);
    return Data;
}

void XSnn_top_Set_shift2(XSnn_top *InstancePtr, u32 Data) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XSnn_top_WriteReg(InstancePtr->Control_BaseAddress, XSNN_TOP_CONTROL_ADDR_SHIFT2_DATA, Data);
}

u32 XSnn_top_Get_shift2(XSnn_top *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XSnn_top_ReadReg(InstancePtr->Control_BaseAddress, XSNN_TOP_CONTROL_ADDR_SHIFT2_DATA);
    return Data;
}

void XSnn_top_Set_th2(XSnn_top *InstancePtr, u32 Data) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XSnn_top_WriteReg(InstancePtr->Control_BaseAddress, XSNN_TOP_CONTROL_ADDR_TH2_DATA, Data);
}

u32 XSnn_top_Get_th2(XSnn_top *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XSnn_top_ReadReg(InstancePtr->Control_BaseAddress, XSNN_TOP_CONTROL_ADDR_TH2_DATA);
    return Data;
}

void XSnn_top_Set_shift3(XSnn_top *InstancePtr, u32 Data) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XSnn_top_WriteReg(InstancePtr->Control_BaseAddress, XSNN_TOP_CONTROL_ADDR_SHIFT3_DATA, Data);
}

u32 XSnn_top_Get_shift3(XSnn_top *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XSnn_top_ReadReg(InstancePtr->Control_BaseAddress, XSNN_TOP_CONTROL_ADDR_SHIFT3_DATA);
    return Data;
}

void XSnn_top_Set_th3(XSnn_top *InstancePtr, u32 Data) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XSnn_top_WriteReg(InstancePtr->Control_BaseAddress, XSNN_TOP_CONTROL_ADDR_TH3_DATA, Data);
}

u32 XSnn_top_Get_th3(XSnn_top *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XSnn_top_ReadReg(InstancePtr->Control_BaseAddress, XSNN_TOP_CONTROL_ADDR_TH3_DATA);
    return Data;
}

u32 XSnn_top_Get_pred_r(XSnn_top *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XSnn_top_ReadReg(InstancePtr->Control_BaseAddress, XSNN_TOP_CONTROL_ADDR_PRED_R_DATA);
    return Data;
}

u32 XSnn_top_Get_pred_r_vld(XSnn_top *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XSnn_top_ReadReg(InstancePtr->Control_BaseAddress, XSNN_TOP_CONTROL_ADDR_PRED_R_CTRL);
    return Data & 0x1;
}

u32 XSnn_top_Get_bfc_BaseAddress(XSnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_BFC_BASE);
}

u32 XSnn_top_Get_bfc_HighAddress(XSnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_BFC_HIGH);
}

u32 XSnn_top_Get_bfc_TotalBytes(XSnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (XSNN_TOP_CONTROL_ADDR_BFC_HIGH - XSNN_TOP_CONTROL_ADDR_BFC_BASE + 1);
}

u32 XSnn_top_Get_bfc_BitWidth(XSnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XSNN_TOP_CONTROL_WIDTH_BFC;
}

u32 XSnn_top_Get_bfc_Depth(XSnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XSNN_TOP_CONTROL_DEPTH_BFC;
}

u32 XSnn_top_Write_bfc_Words(XSnn_top *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XSNN_TOP_CONTROL_ADDR_BFC_HIGH - XSNN_TOP_CONTROL_ADDR_BFC_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(int *)(InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_BFC_BASE + (offset + i)*4) = *(data + i);
    }
    return length;
}

u32 XSnn_top_Read_bfc_Words(XSnn_top *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XSNN_TOP_CONTROL_ADDR_BFC_HIGH - XSNN_TOP_CONTROL_ADDR_BFC_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(int *)(InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_BFC_BASE + (offset + i)*4);
    }
    return length;
}

u32 XSnn_top_Write_bfc_Bytes(XSnn_top *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XSNN_TOP_CONTROL_ADDR_BFC_HIGH - XSNN_TOP_CONTROL_ADDR_BFC_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(char *)(InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_BFC_BASE + offset + i) = *(data + i);
    }
    return length;
}

u32 XSnn_top_Read_bfc_Bytes(XSnn_top *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XSNN_TOP_CONTROL_ADDR_BFC_HIGH - XSNN_TOP_CONTROL_ADDR_BFC_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(char *)(InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_BFC_BASE + offset + i);
    }
    return length;
}

u32 XSnn_top_Get_scores_BaseAddress(XSnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_SCORES_BASE);
}

u32 XSnn_top_Get_scores_HighAddress(XSnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_SCORES_HIGH);
}

u32 XSnn_top_Get_scores_TotalBytes(XSnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (XSNN_TOP_CONTROL_ADDR_SCORES_HIGH - XSNN_TOP_CONTROL_ADDR_SCORES_BASE + 1);
}

u32 XSnn_top_Get_scores_BitWidth(XSnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XSNN_TOP_CONTROL_WIDTH_SCORES;
}

u32 XSnn_top_Get_scores_Depth(XSnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XSNN_TOP_CONTROL_DEPTH_SCORES;
}

u32 XSnn_top_Write_scores_Words(XSnn_top *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XSNN_TOP_CONTROL_ADDR_SCORES_HIGH - XSNN_TOP_CONTROL_ADDR_SCORES_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(int *)(InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_SCORES_BASE + (offset + i)*4) = *(data + i);
    }
    return length;
}

u32 XSnn_top_Read_scores_Words(XSnn_top *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XSNN_TOP_CONTROL_ADDR_SCORES_HIGH - XSNN_TOP_CONTROL_ADDR_SCORES_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(int *)(InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_SCORES_BASE + (offset + i)*4);
    }
    return length;
}

u32 XSnn_top_Write_scores_Bytes(XSnn_top *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XSNN_TOP_CONTROL_ADDR_SCORES_HIGH - XSNN_TOP_CONTROL_ADDR_SCORES_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(char *)(InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_SCORES_BASE + offset + i) = *(data + i);
    }
    return length;
}

u32 XSnn_top_Read_scores_Bytes(XSnn_top *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XSNN_TOP_CONTROL_ADDR_SCORES_HIGH - XSNN_TOP_CONTROL_ADDR_SCORES_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(char *)(InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_SCORES_BASE + offset + i);
    }
    return length;
}

u32 XSnn_top_Get_b1_BaseAddress(XSnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_B1_BASE);
}

u32 XSnn_top_Get_b1_HighAddress(XSnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_B1_HIGH);
}

u32 XSnn_top_Get_b1_TotalBytes(XSnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (XSNN_TOP_CONTROL_ADDR_B1_HIGH - XSNN_TOP_CONTROL_ADDR_B1_BASE + 1);
}

u32 XSnn_top_Get_b1_BitWidth(XSnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XSNN_TOP_CONTROL_WIDTH_B1;
}

u32 XSnn_top_Get_b1_Depth(XSnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XSNN_TOP_CONTROL_DEPTH_B1;
}

u32 XSnn_top_Write_b1_Words(XSnn_top *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XSNN_TOP_CONTROL_ADDR_B1_HIGH - XSNN_TOP_CONTROL_ADDR_B1_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(int *)(InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_B1_BASE + (offset + i)*4) = *(data + i);
    }
    return length;
}

u32 XSnn_top_Read_b1_Words(XSnn_top *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XSNN_TOP_CONTROL_ADDR_B1_HIGH - XSNN_TOP_CONTROL_ADDR_B1_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(int *)(InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_B1_BASE + (offset + i)*4);
    }
    return length;
}

u32 XSnn_top_Write_b1_Bytes(XSnn_top *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XSNN_TOP_CONTROL_ADDR_B1_HIGH - XSNN_TOP_CONTROL_ADDR_B1_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(char *)(InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_B1_BASE + offset + i) = *(data + i);
    }
    return length;
}

u32 XSnn_top_Read_b1_Bytes(XSnn_top *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XSNN_TOP_CONTROL_ADDR_B1_HIGH - XSNN_TOP_CONTROL_ADDR_B1_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(char *)(InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_B1_BASE + offset + i);
    }
    return length;
}

u32 XSnn_top_Get_b2_BaseAddress(XSnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_B2_BASE);
}

u32 XSnn_top_Get_b2_HighAddress(XSnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_B2_HIGH);
}

u32 XSnn_top_Get_b2_TotalBytes(XSnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (XSNN_TOP_CONTROL_ADDR_B2_HIGH - XSNN_TOP_CONTROL_ADDR_B2_BASE + 1);
}

u32 XSnn_top_Get_b2_BitWidth(XSnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XSNN_TOP_CONTROL_WIDTH_B2;
}

u32 XSnn_top_Get_b2_Depth(XSnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XSNN_TOP_CONTROL_DEPTH_B2;
}

u32 XSnn_top_Write_b2_Words(XSnn_top *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XSNN_TOP_CONTROL_ADDR_B2_HIGH - XSNN_TOP_CONTROL_ADDR_B2_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(int *)(InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_B2_BASE + (offset + i)*4) = *(data + i);
    }
    return length;
}

u32 XSnn_top_Read_b2_Words(XSnn_top *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XSNN_TOP_CONTROL_ADDR_B2_HIGH - XSNN_TOP_CONTROL_ADDR_B2_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(int *)(InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_B2_BASE + (offset + i)*4);
    }
    return length;
}

u32 XSnn_top_Write_b2_Bytes(XSnn_top *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XSNN_TOP_CONTROL_ADDR_B2_HIGH - XSNN_TOP_CONTROL_ADDR_B2_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(char *)(InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_B2_BASE + offset + i) = *(data + i);
    }
    return length;
}

u32 XSnn_top_Read_b2_Bytes(XSnn_top *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XSNN_TOP_CONTROL_ADDR_B2_HIGH - XSNN_TOP_CONTROL_ADDR_B2_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(char *)(InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_B2_BASE + offset + i);
    }
    return length;
}

u32 XSnn_top_Get_b3_BaseAddress(XSnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_B3_BASE);
}

u32 XSnn_top_Get_b3_HighAddress(XSnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_B3_HIGH);
}

u32 XSnn_top_Get_b3_TotalBytes(XSnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (XSNN_TOP_CONTROL_ADDR_B3_HIGH - XSNN_TOP_CONTROL_ADDR_B3_BASE + 1);
}

u32 XSnn_top_Get_b3_BitWidth(XSnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XSNN_TOP_CONTROL_WIDTH_B3;
}

u32 XSnn_top_Get_b3_Depth(XSnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XSNN_TOP_CONTROL_DEPTH_B3;
}

u32 XSnn_top_Write_b3_Words(XSnn_top *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XSNN_TOP_CONTROL_ADDR_B3_HIGH - XSNN_TOP_CONTROL_ADDR_B3_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(int *)(InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_B3_BASE + (offset + i)*4) = *(data + i);
    }
    return length;
}

u32 XSnn_top_Read_b3_Words(XSnn_top *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XSNN_TOP_CONTROL_ADDR_B3_HIGH - XSNN_TOP_CONTROL_ADDR_B3_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(int *)(InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_B3_BASE + (offset + i)*4);
    }
    return length;
}

u32 XSnn_top_Write_b3_Bytes(XSnn_top *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XSNN_TOP_CONTROL_ADDR_B3_HIGH - XSNN_TOP_CONTROL_ADDR_B3_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(char *)(InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_B3_BASE + offset + i) = *(data + i);
    }
    return length;
}

u32 XSnn_top_Read_b3_Bytes(XSnn_top *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XSNN_TOP_CONTROL_ADDR_B3_HIGH - XSNN_TOP_CONTROL_ADDR_B3_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(char *)(InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_B3_BASE + offset + i);
    }
    return length;
}

u32 XSnn_top_Get_spikes_BaseAddress(XSnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_SPIKES_BASE);
}

u32 XSnn_top_Get_spikes_HighAddress(XSnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_SPIKES_HIGH);
}

u32 XSnn_top_Get_spikes_TotalBytes(XSnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (XSNN_TOP_CONTROL_ADDR_SPIKES_HIGH - XSNN_TOP_CONTROL_ADDR_SPIKES_BASE + 1);
}

u32 XSnn_top_Get_spikes_BitWidth(XSnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XSNN_TOP_CONTROL_WIDTH_SPIKES;
}

u32 XSnn_top_Get_spikes_Depth(XSnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XSNN_TOP_CONTROL_DEPTH_SPIKES;
}

u32 XSnn_top_Write_spikes_Words(XSnn_top *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XSNN_TOP_CONTROL_ADDR_SPIKES_HIGH - XSNN_TOP_CONTROL_ADDR_SPIKES_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(int *)(InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_SPIKES_BASE + (offset + i)*4) = *(data + i);
    }
    return length;
}

u32 XSnn_top_Read_spikes_Words(XSnn_top *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XSNN_TOP_CONTROL_ADDR_SPIKES_HIGH - XSNN_TOP_CONTROL_ADDR_SPIKES_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(int *)(InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_SPIKES_BASE + (offset + i)*4);
    }
    return length;
}

u32 XSnn_top_Write_spikes_Bytes(XSnn_top *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XSNN_TOP_CONTROL_ADDR_SPIKES_HIGH - XSNN_TOP_CONTROL_ADDR_SPIKES_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(char *)(InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_SPIKES_BASE + offset + i) = *(data + i);
    }
    return length;
}

u32 XSnn_top_Read_spikes_Bytes(XSnn_top *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XSNN_TOP_CONTROL_ADDR_SPIKES_HIGH - XSNN_TOP_CONTROL_ADDR_SPIKES_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(char *)(InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_SPIKES_BASE + offset + i);
    }
    return length;
}

u32 XSnn_top_Get_wfc_BaseAddress(XSnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_WFC_BASE);
}

u32 XSnn_top_Get_wfc_HighAddress(XSnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_WFC_HIGH);
}

u32 XSnn_top_Get_wfc_TotalBytes(XSnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (XSNN_TOP_CONTROL_ADDR_WFC_HIGH - XSNN_TOP_CONTROL_ADDR_WFC_BASE + 1);
}

u32 XSnn_top_Get_wfc_BitWidth(XSnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XSNN_TOP_CONTROL_WIDTH_WFC;
}

u32 XSnn_top_Get_wfc_Depth(XSnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XSNN_TOP_CONTROL_DEPTH_WFC;
}

u32 XSnn_top_Write_wfc_Words(XSnn_top *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XSNN_TOP_CONTROL_ADDR_WFC_HIGH - XSNN_TOP_CONTROL_ADDR_WFC_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(int *)(InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_WFC_BASE + (offset + i)*4) = *(data + i);
    }
    return length;
}

u32 XSnn_top_Read_wfc_Words(XSnn_top *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XSNN_TOP_CONTROL_ADDR_WFC_HIGH - XSNN_TOP_CONTROL_ADDR_WFC_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(int *)(InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_WFC_BASE + (offset + i)*4);
    }
    return length;
}

u32 XSnn_top_Write_wfc_Bytes(XSnn_top *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XSNN_TOP_CONTROL_ADDR_WFC_HIGH - XSNN_TOP_CONTROL_ADDR_WFC_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(char *)(InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_WFC_BASE + offset + i) = *(data + i);
    }
    return length;
}

u32 XSnn_top_Read_wfc_Bytes(XSnn_top *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XSNN_TOP_CONTROL_ADDR_WFC_HIGH - XSNN_TOP_CONTROL_ADDR_WFC_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(char *)(InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_WFC_BASE + offset + i);
    }
    return length;
}

u32 XSnn_top_Get_x_BaseAddress(XSnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_X_BASE);
}

u32 XSnn_top_Get_x_HighAddress(XSnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_X_HIGH);
}

u32 XSnn_top_Get_x_TotalBytes(XSnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (XSNN_TOP_CONTROL_ADDR_X_HIGH - XSNN_TOP_CONTROL_ADDR_X_BASE + 1);
}

u32 XSnn_top_Get_x_BitWidth(XSnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XSNN_TOP_CONTROL_WIDTH_X;
}

u32 XSnn_top_Get_x_Depth(XSnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XSNN_TOP_CONTROL_DEPTH_X;
}

u32 XSnn_top_Write_x_Words(XSnn_top *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XSNN_TOP_CONTROL_ADDR_X_HIGH - XSNN_TOP_CONTROL_ADDR_X_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(int *)(InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_X_BASE + (offset + i)*4) = *(data + i);
    }
    return length;
}

u32 XSnn_top_Read_x_Words(XSnn_top *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XSNN_TOP_CONTROL_ADDR_X_HIGH - XSNN_TOP_CONTROL_ADDR_X_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(int *)(InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_X_BASE + (offset + i)*4);
    }
    return length;
}

u32 XSnn_top_Write_x_Bytes(XSnn_top *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XSNN_TOP_CONTROL_ADDR_X_HIGH - XSNN_TOP_CONTROL_ADDR_X_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(char *)(InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_X_BASE + offset + i) = *(data + i);
    }
    return length;
}

u32 XSnn_top_Read_x_Bytes(XSnn_top *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XSNN_TOP_CONTROL_ADDR_X_HIGH - XSNN_TOP_CONTROL_ADDR_X_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(char *)(InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_X_BASE + offset + i);
    }
    return length;
}

u32 XSnn_top_Get_w1_BaseAddress(XSnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_W1_BASE);
}

u32 XSnn_top_Get_w1_HighAddress(XSnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_W1_HIGH);
}

u32 XSnn_top_Get_w1_TotalBytes(XSnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (XSNN_TOP_CONTROL_ADDR_W1_HIGH - XSNN_TOP_CONTROL_ADDR_W1_BASE + 1);
}

u32 XSnn_top_Get_w1_BitWidth(XSnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XSNN_TOP_CONTROL_WIDTH_W1;
}

u32 XSnn_top_Get_w1_Depth(XSnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XSNN_TOP_CONTROL_DEPTH_W1;
}

u32 XSnn_top_Write_w1_Words(XSnn_top *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XSNN_TOP_CONTROL_ADDR_W1_HIGH - XSNN_TOP_CONTROL_ADDR_W1_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(int *)(InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_W1_BASE + (offset + i)*4) = *(data + i);
    }
    return length;
}

u32 XSnn_top_Read_w1_Words(XSnn_top *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XSNN_TOP_CONTROL_ADDR_W1_HIGH - XSNN_TOP_CONTROL_ADDR_W1_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(int *)(InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_W1_BASE + (offset + i)*4);
    }
    return length;
}

u32 XSnn_top_Write_w1_Bytes(XSnn_top *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XSNN_TOP_CONTROL_ADDR_W1_HIGH - XSNN_TOP_CONTROL_ADDR_W1_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(char *)(InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_W1_BASE + offset + i) = *(data + i);
    }
    return length;
}

u32 XSnn_top_Read_w1_Bytes(XSnn_top *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XSNN_TOP_CONTROL_ADDR_W1_HIGH - XSNN_TOP_CONTROL_ADDR_W1_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(char *)(InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_W1_BASE + offset + i);
    }
    return length;
}

u32 XSnn_top_Get_w2_BaseAddress(XSnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_W2_BASE);
}

u32 XSnn_top_Get_w2_HighAddress(XSnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_W2_HIGH);
}

u32 XSnn_top_Get_w2_TotalBytes(XSnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (XSNN_TOP_CONTROL_ADDR_W2_HIGH - XSNN_TOP_CONTROL_ADDR_W2_BASE + 1);
}

u32 XSnn_top_Get_w2_BitWidth(XSnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XSNN_TOP_CONTROL_WIDTH_W2;
}

u32 XSnn_top_Get_w2_Depth(XSnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XSNN_TOP_CONTROL_DEPTH_W2;
}

u32 XSnn_top_Write_w2_Words(XSnn_top *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XSNN_TOP_CONTROL_ADDR_W2_HIGH - XSNN_TOP_CONTROL_ADDR_W2_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(int *)(InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_W2_BASE + (offset + i)*4) = *(data + i);
    }
    return length;
}

u32 XSnn_top_Read_w2_Words(XSnn_top *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XSNN_TOP_CONTROL_ADDR_W2_HIGH - XSNN_TOP_CONTROL_ADDR_W2_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(int *)(InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_W2_BASE + (offset + i)*4);
    }
    return length;
}

u32 XSnn_top_Write_w2_Bytes(XSnn_top *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XSNN_TOP_CONTROL_ADDR_W2_HIGH - XSNN_TOP_CONTROL_ADDR_W2_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(char *)(InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_W2_BASE + offset + i) = *(data + i);
    }
    return length;
}

u32 XSnn_top_Read_w2_Bytes(XSnn_top *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XSNN_TOP_CONTROL_ADDR_W2_HIGH - XSNN_TOP_CONTROL_ADDR_W2_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(char *)(InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_W2_BASE + offset + i);
    }
    return length;
}

u32 XSnn_top_Get_w3_BaseAddress(XSnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_W3_BASE);
}

u32 XSnn_top_Get_w3_HighAddress(XSnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_W3_HIGH);
}

u32 XSnn_top_Get_w3_TotalBytes(XSnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (XSNN_TOP_CONTROL_ADDR_W3_HIGH - XSNN_TOP_CONTROL_ADDR_W3_BASE + 1);
}

u32 XSnn_top_Get_w3_BitWidth(XSnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XSNN_TOP_CONTROL_WIDTH_W3;
}

u32 XSnn_top_Get_w3_Depth(XSnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XSNN_TOP_CONTROL_DEPTH_W3;
}

u32 XSnn_top_Write_w3_Words(XSnn_top *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XSNN_TOP_CONTROL_ADDR_W3_HIGH - XSNN_TOP_CONTROL_ADDR_W3_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(int *)(InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_W3_BASE + (offset + i)*4) = *(data + i);
    }
    return length;
}

u32 XSnn_top_Read_w3_Words(XSnn_top *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XSNN_TOP_CONTROL_ADDR_W3_HIGH - XSNN_TOP_CONTROL_ADDR_W3_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(int *)(InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_W3_BASE + (offset + i)*4);
    }
    return length;
}

u32 XSnn_top_Write_w3_Bytes(XSnn_top *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XSNN_TOP_CONTROL_ADDR_W3_HIGH - XSNN_TOP_CONTROL_ADDR_W3_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(char *)(InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_W3_BASE + offset + i) = *(data + i);
    }
    return length;
}

u32 XSnn_top_Read_w3_Bytes(XSnn_top *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XSNN_TOP_CONTROL_ADDR_W3_HIGH - XSNN_TOP_CONTROL_ADDR_W3_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(char *)(InstancePtr->Control_BaseAddress + XSNN_TOP_CONTROL_ADDR_W3_BASE + offset + i);
    }
    return length;
}

void XSnn_top_InterruptGlobalEnable(XSnn_top *InstancePtr) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XSnn_top_WriteReg(InstancePtr->Control_BaseAddress, XSNN_TOP_CONTROL_ADDR_GIE, 1);
}

void XSnn_top_InterruptGlobalDisable(XSnn_top *InstancePtr) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XSnn_top_WriteReg(InstancePtr->Control_BaseAddress, XSNN_TOP_CONTROL_ADDR_GIE, 0);
}

void XSnn_top_InterruptEnable(XSnn_top *InstancePtr, u32 Mask) {
    u32 Register;

    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Register =  XSnn_top_ReadReg(InstancePtr->Control_BaseAddress, XSNN_TOP_CONTROL_ADDR_IER);
    XSnn_top_WriteReg(InstancePtr->Control_BaseAddress, XSNN_TOP_CONTROL_ADDR_IER, Register | Mask);
}

void XSnn_top_InterruptDisable(XSnn_top *InstancePtr, u32 Mask) {
    u32 Register;

    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Register =  XSnn_top_ReadReg(InstancePtr->Control_BaseAddress, XSNN_TOP_CONTROL_ADDR_IER);
    XSnn_top_WriteReg(InstancePtr->Control_BaseAddress, XSNN_TOP_CONTROL_ADDR_IER, Register & (~Mask));
}

void XSnn_top_InterruptClear(XSnn_top *InstancePtr, u32 Mask) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XSnn_top_WriteReg(InstancePtr->Control_BaseAddress, XSNN_TOP_CONTROL_ADDR_ISR, Mask);
}

u32 XSnn_top_InterruptGetEnabled(XSnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XSnn_top_ReadReg(InstancePtr->Control_BaseAddress, XSNN_TOP_CONTROL_ADDR_IER);
}

u32 XSnn_top_InterruptGetStatus(XSnn_top *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XSnn_top_ReadReg(InstancePtr->Control_BaseAddress, XSNN_TOP_CONTROL_ADDR_ISR);
}

