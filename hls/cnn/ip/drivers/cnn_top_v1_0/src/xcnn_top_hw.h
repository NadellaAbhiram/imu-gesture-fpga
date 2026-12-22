// ==============================================================
// Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2026.1 (64-bit)
// Tool Version Limit: 2026.06
// Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
// Copyright 2022-2026 Advanced Micro Devices, Inc. All Rights Reserved.
// 
// ==============================================================
// control
// 0x0000 : Control signals
//          bit 0  - ap_start (Read/Write/COH)
//          bit 1  - ap_done (Read/COR)
//          bit 2  - ap_idle (Read)
//          bit 3  - ap_ready (Read/COR)
//          bit 7  - auto_restart (Read/Write)
//          bit 9  - interrupt (Read)
//          others - reserved
// 0x0004 : Global Interrupt Enable Register
//          bit 0  - Global Interrupt Enable (Read/Write)
//          others - reserved
// 0x0008 : IP Interrupt Enable Register (Read/Write)
//          bit 0 - enable ap_done interrupt (Read/Write)
//          bit 1 - enable ap_ready interrupt (Read/Write)
//          others - reserved
// 0x000c : IP Interrupt Status Register (Read/TOW)
//          bit 0 - ap_done (Read/TOW)
//          bit 1 - ap_ready (Read/TOW)
//          others - reserved
// 0x0010 : Data signal of shift1
//          bit 31~0 - shift1[31:0] (Read/Write)
// 0x0014 : reserved
// 0x0018 : Data signal of shift2
//          bit 31~0 - shift2[31:0] (Read/Write)
// 0x001c : reserved
// 0x0020 : Data signal of shift3
//          bit 31~0 - shift3[31:0] (Read/Write)
// 0x0024 : reserved
// 0x0028 : Data signal of pred_r
//          bit 31~0 - pred_r[31:0] (Read)
// 0x002c : Control signal of pred_r
//          bit 0  - pred_r_ap_vld (Read/COR)
//          others - reserved
// 0x0040 ~
// 0x007f : Memory 'bfc' (5 * 48b)
//          Word 2n   : bit [31:0] - bfc[n][31: 0]
//          Word 2n+1 : bit [15:0] - bfc[n][47:32]
//                      others     - reserved
// 0x0080 ~
// 0x00ff : Memory 'b1' (16 * 48b)
//          Word 2n   : bit [31:0] - b1[n][31: 0]
//          Word 2n+1 : bit [15:0] - b1[n][47:32]
//                      others     - reserved
// 0x0100 ~
// 0x01ff : Memory 'b2' (32 * 48b)
//          Word 2n   : bit [31:0] - b2[n][31: 0]
//          Word 2n+1 : bit [15:0] - b2[n][47:32]
//                      others     - reserved
// 0x0200 ~
// 0x02ff : Memory 'b3' (32 * 48b)
//          Word 2n   : bit [31:0] - b3[n][31: 0]
//          Word 2n+1 : bit [15:0] - b3[n][47:32]
//                      others     - reserved
// 0x0300 ~
// 0x033f : Memory 'scores' (5 * 48b)
//          Word 2n   : bit [31:0] - scores[n][31: 0]
//          Word 2n+1 : bit [15:0] - scores[n][47:32]
//                      others     - reserved
// 0x0400 ~
// 0x07ff : Memory 'w1' (480 * 16b)
//          Word n : bit [15: 0] - w1[2n]
//                   bit [31:16] - w1[2n+1]
// 0x0800 ~
// 0x0fff : Memory 'wfc' (960 * 16b)
//          Word n : bit [15: 0] - wfc[2n]
//                   bit [31:16] - wfc[2n+1]
// 0x1000 ~
// 0x1fff : Memory 'x' (2496 * 8b)
//          Word n : bit [ 7: 0] - x[4n]
//                   bit [15: 8] - x[4n+1]
//                   bit [23:16] - x[4n+2]
//                   bit [31:24] - x[4n+3]
// 0x2000 ~
// 0x3fff : Memory 'w2' (2560 * 16b)
//          Word n : bit [15: 0] - w2[2n]
//                   bit [31:16] - w2[2n+1]
// 0x4000 ~
// 0x7fff : Memory 'w3' (5120 * 16b)
//          Word n : bit [15: 0] - w3[2n]
//                   bit [31:16] - w3[2n+1]
// (SC = Self Clear, COR = Clear on Read, TOW = Toggle on Write, COH = Clear on Handshake)

#define XCNN_TOP_CONTROL_ADDR_AP_CTRL     0x0000
#define XCNN_TOP_CONTROL_ADDR_GIE         0x0004
#define XCNN_TOP_CONTROL_ADDR_IER         0x0008
#define XCNN_TOP_CONTROL_ADDR_ISR         0x000c
#define XCNN_TOP_CONTROL_ADDR_SHIFT1_DATA 0x0010
#define XCNN_TOP_CONTROL_BITS_SHIFT1_DATA 32
#define XCNN_TOP_CONTROL_ADDR_SHIFT2_DATA 0x0018
#define XCNN_TOP_CONTROL_BITS_SHIFT2_DATA 32
#define XCNN_TOP_CONTROL_ADDR_SHIFT3_DATA 0x0020
#define XCNN_TOP_CONTROL_BITS_SHIFT3_DATA 32
#define XCNN_TOP_CONTROL_ADDR_PRED_R_DATA 0x0028
#define XCNN_TOP_CONTROL_BITS_PRED_R_DATA 32
#define XCNN_TOP_CONTROL_ADDR_PRED_R_CTRL 0x002c
#define XCNN_TOP_CONTROL_ADDR_BFC_BASE    0x0040
#define XCNN_TOP_CONTROL_ADDR_BFC_HIGH    0x007f
#define XCNN_TOP_CONTROL_WIDTH_BFC        48
#define XCNN_TOP_CONTROL_DEPTH_BFC        5
#define XCNN_TOP_CONTROL_ADDR_B1_BASE     0x0080
#define XCNN_TOP_CONTROL_ADDR_B1_HIGH     0x00ff
#define XCNN_TOP_CONTROL_WIDTH_B1         48
#define XCNN_TOP_CONTROL_DEPTH_B1         16
#define XCNN_TOP_CONTROL_ADDR_B2_BASE     0x0100
#define XCNN_TOP_CONTROL_ADDR_B2_HIGH     0x01ff
#define XCNN_TOP_CONTROL_WIDTH_B2         48
#define XCNN_TOP_CONTROL_DEPTH_B2         32
#define XCNN_TOP_CONTROL_ADDR_B3_BASE     0x0200
#define XCNN_TOP_CONTROL_ADDR_B3_HIGH     0x02ff
#define XCNN_TOP_CONTROL_WIDTH_B3         48
#define XCNN_TOP_CONTROL_DEPTH_B3         32
#define XCNN_TOP_CONTROL_ADDR_SCORES_BASE 0x0300
#define XCNN_TOP_CONTROL_ADDR_SCORES_HIGH 0x033f
#define XCNN_TOP_CONTROL_WIDTH_SCORES     48
#define XCNN_TOP_CONTROL_DEPTH_SCORES     5
#define XCNN_TOP_CONTROL_ADDR_W1_BASE     0x0400
#define XCNN_TOP_CONTROL_ADDR_W1_HIGH     0x07ff
#define XCNN_TOP_CONTROL_WIDTH_W1         16
#define XCNN_TOP_CONTROL_DEPTH_W1         480
#define XCNN_TOP_CONTROL_ADDR_WFC_BASE    0x0800
#define XCNN_TOP_CONTROL_ADDR_WFC_HIGH    0x0fff
#define XCNN_TOP_CONTROL_WIDTH_WFC        16
#define XCNN_TOP_CONTROL_DEPTH_WFC        960
#define XCNN_TOP_CONTROL_ADDR_X_BASE      0x1000
#define XCNN_TOP_CONTROL_ADDR_X_HIGH      0x1fff
#define XCNN_TOP_CONTROL_WIDTH_X          8
#define XCNN_TOP_CONTROL_DEPTH_X          2496
#define XCNN_TOP_CONTROL_ADDR_W2_BASE     0x2000
#define XCNN_TOP_CONTROL_ADDR_W2_HIGH     0x3fff
#define XCNN_TOP_CONTROL_WIDTH_W2         16
#define XCNN_TOP_CONTROL_DEPTH_W2         2560
#define XCNN_TOP_CONTROL_ADDR_W3_BASE     0x4000
#define XCNN_TOP_CONTROL_ADDR_W3_HIGH     0x7fff
#define XCNN_TOP_CONTROL_WIDTH_W3         16
#define XCNN_TOP_CONTROL_DEPTH_W3         5120

