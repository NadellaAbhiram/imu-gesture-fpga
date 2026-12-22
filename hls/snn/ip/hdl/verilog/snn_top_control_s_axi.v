// ==============================================================
// Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2026.1 (64-bit)
// Tool Version Limit: 2026.06
// Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
// Copyright 2022-2026 Advanced Micro Devices, Inc. All Rights Reserved.
// 
// ==============================================================
`timescale 1ns/1ps
(* DowngradeIPIdentifiedWarnings="yes" *) module snn_top_control_s_axi
#(parameter
    C_S_AXI_ADDR_WIDTH = 16,
    C_S_AXI_DATA_WIDTH = 32
)(
    input  wire                          ACLK,
    input  wire                          ARESET,
    input  wire                          ACLK_EN,
    input  wire [C_S_AXI_ADDR_WIDTH-1:0] AWADDR,
    input  wire                          AWVALID,
    output wire                          AWREADY,
    input  wire [C_S_AXI_DATA_WIDTH-1:0] WDATA,
    input  wire [C_S_AXI_DATA_WIDTH/8-1:0] WSTRB,
    input  wire                          WVALID,
    output wire                          WREADY,
    output wire [1:0]                    BRESP,
    output wire                          BVALID,
    input  wire                          BREADY,
    input  wire [C_S_AXI_ADDR_WIDTH-1:0] ARADDR,
    input  wire                          ARVALID,
    output wire                          ARREADY,
    output wire [C_S_AXI_DATA_WIDTH-1:0] RDATA,
    output wire [1:0]                    RRESP,
    output wire                          RVALID,
    input  wire                          RREADY,
    output wire                          interrupt,
    output wire [31:0]                   shift1,
    output wire [31:0]                   th1,
    output wire [31:0]                   shift2,
    output wire [31:0]                   th2,
    output wire [31:0]                   shift3,
    output wire [31:0]                   th3,
    input  wire [2:0]                    bfc_address0,
    input  wire                          bfc_ce0,
    output wire [31:0]                   bfc_q0,
    input  wire [2:0]                    scores_address0,
    input  wire                          scores_ce0,
    input  wire                          scores_we0,
    input  wire [31:0]                   scores_d0,
    input  wire [4:0]                    b1_address0,
    input  wire                          b1_ce0,
    output wire [31:0]                   b1_q0,
    input  wire [4:0]                    b2_address0,
    input  wire                          b2_ce0,
    output wire [31:0]                   b2_q0,
    input  wire [4:0]                    b3_address0,
    input  wire                          b3_ce0,
    output wire [31:0]                   b3_q0,
    input  wire [31:0]                   pred_r,
    input  wire                          pred_r_ap_vld,
    input  wire [1:0]                    spikes_address0,
    input  wire                          spikes_ce0,
    input  wire                          spikes_we0,
    input  wire [31:0]                   spikes_d0,
    input  wire [9:0]                    wfc_address0,
    input  wire                          wfc_ce0,
    output wire [15:0]                   wfc_q0,
    input  wire [11:0]                   x_address0,
    input  wire                          x_ce0,
    output wire [7:0]                    x_q0,
    input  wire [10:0]                   w1_address0,
    input  wire                          w1_ce0,
    output wire [15:0]                   w1_q0,
    input  wire [12:0]                   w2_address0,
    input  wire                          w2_ce0,
    output wire [15:0]                   w2_q0,
    input  wire [12:0]                   w3_address0,
    input  wire                          w3_ce0,
    output wire [15:0]                   w3_q0,
    output wire                          ap_start,
    input  wire                          ap_done,
    input  wire                          ap_ready,
    input  wire                          ap_idle
);
//------------------------Address Info-------------------
// Protocol Used: ap_ctrl_hs
//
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
// 0x0018 : Data signal of th1
//          bit 31~0 - th1[31:0] (Read/Write)
// 0x001c : reserved
// 0x0020 : Data signal of shift2
//          bit 31~0 - shift2[31:0] (Read/Write)
// 0x0024 : reserved
// 0x0028 : Data signal of th2
//          bit 31~0 - th2[31:0] (Read/Write)
// 0x002c : reserved
// 0x0030 : Data signal of shift3
//          bit 31~0 - shift3[31:0] (Read/Write)
// 0x0034 : reserved
// 0x0038 : Data signal of th3
//          bit 31~0 - th3[31:0] (Read/Write)
// 0x003c : reserved
// 0x0200 : Data signal of pred_r
//          bit 31~0 - pred_r[31:0] (Read)
// 0x0204 : Control signal of pred_r
//          bit 0  - pred_r_ap_vld (Read/COR)
//          others - reserved
// 0x0040 ~
// 0x005f : Memory 'bfc' (5 * 32b)
//          Word n : bit [31:0] - bfc[n]
// 0x0060 ~
// 0x007f : Memory 'scores' (5 * 32b)
//          Word n : bit [31:0] - scores[n]
// 0x0080 ~
// 0x00ff : Memory 'b1' (24 * 32b)
//          Word n : bit [31:0] - b1[n]
// 0x0100 ~
// 0x017f : Memory 'b2' (32 * 32b)
//          Word n : bit [31:0] - b2[n]
// 0x0180 ~
// 0x01ff : Memory 'b3' (32 * 32b)
//          Word n : bit [31:0] - b3[n]
// 0x0210 ~
// 0x021f : Memory 'spikes' (4 * 32b)
//          Word n : bit [31:0] - spikes[n]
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
// 0x2fff : Memory 'w1' (2016 * 16b)
//          Word n : bit [15: 0] - w1[2n]
//                   bit [31:16] - w1[2n+1]
// 0x4000 ~
// 0x7fff : Memory 'w2' (5376 * 16b)
//          Word n : bit [15: 0] - w2[2n]
//                   bit [31:16] - w2[2n+1]
// 0x8000 ~
// 0xbfff : Memory 'w3' (7168 * 16b)
//          Word n : bit [15: 0] - w3[2n]
//                   bit [31:16] - w3[2n+1]
// (SC = Self Clear, COR = Clear on Read, TOW = Toggle on Write, COH = Clear on Handshake)

//------------------------Parameter----------------------
localparam
    ADDR_AP_CTRL       = 16'h0000,
    ADDR_GIE           = 16'h0004,
    ADDR_IER           = 16'h0008,
    ADDR_ISR           = 16'h000c,
    ADDR_SHIFT1_DATA_0 = 16'h0010,
    ADDR_SHIFT1_CTRL   = 16'h0014,
    ADDR_TH1_DATA_0    = 16'h0018,
    ADDR_TH1_CTRL      = 16'h001c,
    ADDR_SHIFT2_DATA_0 = 16'h0020,
    ADDR_SHIFT2_CTRL   = 16'h0024,
    ADDR_TH2_DATA_0    = 16'h0028,
    ADDR_TH2_CTRL      = 16'h002c,
    ADDR_SHIFT3_DATA_0 = 16'h0030,
    ADDR_SHIFT3_CTRL   = 16'h0034,
    ADDR_TH3_DATA_0    = 16'h0038,
    ADDR_TH3_CTRL      = 16'h003c,
    ADDR_PRED_R_DATA_0 = 16'h0200,
    ADDR_PRED_R_CTRL   = 16'h0204,
    ADDR_BFC_BASE      = 16'h0040,
    ADDR_BFC_HIGH      = 16'h005f,
    ADDR_SCORES_BASE   = 16'h0060,
    ADDR_SCORES_HIGH   = 16'h007f,
    ADDR_B1_BASE       = 16'h0080,
    ADDR_B1_HIGH       = 16'h00ff,
    ADDR_B2_BASE       = 16'h0100,
    ADDR_B2_HIGH       = 16'h017f,
    ADDR_B3_BASE       = 16'h0180,
    ADDR_B3_HIGH       = 16'h01ff,
    ADDR_SPIKES_BASE   = 16'h0210,
    ADDR_SPIKES_HIGH   = 16'h021f,
    ADDR_WFC_BASE      = 16'h0800,
    ADDR_WFC_HIGH      = 16'h0fff,
    ADDR_X_BASE        = 16'h1000,
    ADDR_X_HIGH        = 16'h1fff,
    ADDR_W1_BASE       = 16'h2000,
    ADDR_W1_HIGH       = 16'h2fff,
    ADDR_W2_BASE       = 16'h4000,
    ADDR_W2_HIGH       = 16'h7fff,
    ADDR_W3_BASE       = 16'h8000,
    ADDR_W3_HIGH       = 16'hbfff,
    WRIDLE             = 2'd0,
    WRDATA             = 2'd1,
    WRRESP             = 2'd2,
    WRRESET            = 2'd3,
    RDIDLE             = 2'd0,
    RDDATA             = 2'd1,
    RDRESET            = 2'd2,
    ADDR_BITS                = 16;

//------------------------Local signal-------------------
    reg  [1:0]                    wstate = WRRESET;
    reg  [1:0]                    wnext;
    reg  [ADDR_BITS-1:0]          waddr;
    wire [C_S_AXI_DATA_WIDTH-1:0] wmask;
    wire                          aw_hs;
    wire                          w_hs;
    reg  [1:0]                    rstate = RDRESET;
    reg  [1:0]                    rnext;
    reg  [C_S_AXI_DATA_WIDTH-1:0] rdata;
    wire                          ar_hs;
    wire [ADDR_BITS-1:0]          raddr;
    // internal registers
    reg                           int_ap_idle = 1'b0;
    reg                           int_ap_ready = 1'b0;
    wire                          task_ap_ready;
    reg                           int_ap_done = 1'b0;
    wire                          task_ap_done;
    reg                           int_task_ap_done = 1'b0;
    reg                           int_ap_start = 1'b0;
    reg                           int_interrupt = 1'b0;
    reg                           int_auto_restart = 1'b0;
    reg                           auto_restart_status = 1'b0;
    wire                          auto_restart_done;
    reg                           int_gie = 1'b0;
    reg  [1:0]                    int_ier = 2'b0;
    reg  [1:0]                    int_isr = 2'b0;
    reg  [31:0]                   int_shift1 = 'b0;
    reg  [31:0]                   int_th1 = 'b0;
    reg  [31:0]                   int_shift2 = 'b0;
    reg  [31:0]                   int_th2 = 'b0;
    reg  [31:0]                   int_shift3 = 'b0;
    reg  [31:0]                   int_th3 = 'b0;
    reg                           int_pred_r_ap_vld;
    reg  [31:0]                   int_pred_r = 'b0;
    // memory signals
    wire [2:0]                    int_bfc_address0;
    wire                          int_bfc_ce0;
    wire [31:0]                   int_bfc_q0;
    wire [2:0]                    int_bfc_address1;
    wire                          int_bfc_ce1;
    wire [3:0]                    int_bfc_be1;
    wire                          int_bfc_we1;
    wire [31:0]                   int_bfc_d1;
    wire [31:0]                   int_bfc_q1;
    reg                           int_bfc_read;
    reg                           int_bfc_write;
    wire [2:0]                    int_scores_address0;
    wire                          int_scores_ce0;
    wire [3:0]                    int_scores_be0;
    wire [31:0]                   int_scores_d0;
    wire [2:0]                    int_scores_address1;
    wire                          int_scores_ce1;
    wire [31:0]                   int_scores_q1;
    reg                           int_scores_read;
    reg                           int_scores_write;
    wire [4:0]                    int_b1_address0;
    wire                          int_b1_ce0;
    wire [31:0]                   int_b1_q0;
    wire [4:0]                    int_b1_address1;
    wire                          int_b1_ce1;
    wire [3:0]                    int_b1_be1;
    wire                          int_b1_we1;
    wire [31:0]                   int_b1_d1;
    wire [31:0]                   int_b1_q1;
    reg                           int_b1_read;
    reg                           int_b1_write;
    wire [4:0]                    int_b2_address0;
    wire                          int_b2_ce0;
    wire [31:0]                   int_b2_q0;
    wire [4:0]                    int_b2_address1;
    wire                          int_b2_ce1;
    wire [3:0]                    int_b2_be1;
    wire                          int_b2_we1;
    wire [31:0]                   int_b2_d1;
    wire [31:0]                   int_b2_q1;
    reg                           int_b2_read;
    reg                           int_b2_write;
    wire [4:0]                    int_b3_address0;
    wire                          int_b3_ce0;
    wire [31:0]                   int_b3_q0;
    wire [4:0]                    int_b3_address1;
    wire                          int_b3_ce1;
    wire [3:0]                    int_b3_be1;
    wire                          int_b3_we1;
    wire [31:0]                   int_b3_d1;
    wire [31:0]                   int_b3_q1;
    reg                           int_b3_read;
    reg                           int_b3_write;
    wire [1:0]                    int_spikes_address0;
    wire                          int_spikes_ce0;
    wire [3:0]                    int_spikes_be0;
    wire [31:0]                   int_spikes_d0;
    wire [1:0]                    int_spikes_address1;
    wire                          int_spikes_ce1;
    wire [31:0]                   int_spikes_q1;
    reg                           int_spikes_read;
    reg                           int_spikes_write;
    wire [8:0]                    int_wfc_address0;
    wire                          int_wfc_ce0;
    wire [31:0]                   int_wfc_q0;
    wire [8:0]                    int_wfc_address1;
    wire                          int_wfc_ce1;
    wire [3:0]                    int_wfc_be1;
    wire                          int_wfc_we1;
    wire [31:0]                   int_wfc_d1;
    wire [31:0]                   int_wfc_q1;
    reg                           int_wfc_read;
    reg                           int_wfc_write;
    wire [0:0]                    wfc_shift0;
    reg  [0:0]                    int_wfc_shift0;
    wire [9:0]                    int_x_address0;
    wire                          int_x_ce0;
    wire [31:0]                   int_x_q0;
    wire [9:0]                    int_x_address1;
    wire                          int_x_ce1;
    wire [3:0]                    int_x_be1;
    wire                          int_x_we1;
    wire [31:0]                   int_x_d1;
    wire [31:0]                   int_x_q1;
    reg                           int_x_read;
    reg                           int_x_write;
    wire [1:0]                    x_shift0;
    reg  [1:0]                    int_x_shift0;
    wire [9:0]                    int_w1_address0;
    wire                          int_w1_ce0;
    wire [31:0]                   int_w1_q0;
    wire [9:0]                    int_w1_address1;
    wire                          int_w1_ce1;
    wire [3:0]                    int_w1_be1;
    wire                          int_w1_we1;
    wire [31:0]                   int_w1_d1;
    wire [31:0]                   int_w1_q1;
    reg                           int_w1_read;
    reg                           int_w1_write;
    wire [0:0]                    w1_shift0;
    reg  [0:0]                    int_w1_shift0;
    wire [11:0]                   int_w2_address0;
    wire                          int_w2_ce0;
    wire [31:0]                   int_w2_q0;
    wire [11:0]                   int_w2_address1;
    wire                          int_w2_ce1;
    wire [3:0]                    int_w2_be1;
    wire                          int_w2_we1;
    wire [31:0]                   int_w2_d1;
    wire [31:0]                   int_w2_q1;
    reg                           int_w2_read;
    reg                           int_w2_write;
    wire [0:0]                    w2_shift0;
    reg  [0:0]                    int_w2_shift0;
    wire [11:0]                   int_w3_address0;
    wire                          int_w3_ce0;
    wire [31:0]                   int_w3_q0;
    wire [11:0]                   int_w3_address1;
    wire                          int_w3_ce1;
    wire [3:0]                    int_w3_be1;
    wire                          int_w3_we1;
    wire [31:0]                   int_w3_d1;
    wire [31:0]                   int_w3_q1;
    reg                           int_w3_read;
    reg                           int_w3_write;
    wire [0:0]                    w3_shift0;
    reg  [0:0]                    int_w3_shift0;

//------------------------Instantiation------------------
// int_bfc
snn_top_control_s_axi_ram #(
    .MEM_STYLE  ( "auto" ),
    .MEM_TYPE   ( "2P" ),
    .BYTE_WIDTH ( 8 ),
    .WIDTH      ( 32 ),
    .BYTES      ( 4 ),
    .DEPTH      ( 5 )
) int_bfc (
    .clk0       ( ACLK ),
    .address0   ( int_bfc_address0 ),
    .ce0        ( int_bfc_ce0 ),
    .we0        ( {4{1'b0}} ),
    .d0         ( {32{1'b0}} ),
    .q0         ( int_bfc_q0 ),
    .clk1       ( ACLK ),
    .address1   ( int_bfc_address1 ),
    .ce1        ( int_bfc_ce1 ),
    .we1        ( int_bfc_be1 ),
    .d1         ( int_bfc_d1 ),
    .q1         ( int_bfc_q1 )
);
// int_scores
snn_top_control_s_axi_ram #(
    .MEM_STYLE  ( "auto" ),
    .MEM_TYPE   ( "S2P" ),
    .BYTE_WIDTH ( 8 ),
    .WIDTH      ( 32 ),
    .BYTES      ( 4 ),
    .DEPTH      ( 5 )
) int_scores (
    .clk0       ( ACLK ),
    .address0   ( int_scores_address0 ),
    .ce0        ( int_scores_ce0 ),
    .we0        ( int_scores_be0 ),
    .d0         ( int_scores_d0 ),
    .q0         (  ),
    .clk1       ( ACLK ),
    .address1   ( int_scores_address1 ),
    .ce1        ( int_scores_ce1 ),
    .we1        ( {4{1'b0}} ),
    .d1         ( {32{1'b0}} ),
    .q1         ( int_scores_q1 )
);
// int_b1
snn_top_control_s_axi_ram #(
    .MEM_STYLE  ( "auto" ),
    .MEM_TYPE   ( "2P" ),
    .BYTE_WIDTH ( 8 ),
    .WIDTH      ( 32 ),
    .BYTES      ( 4 ),
    .DEPTH      ( 24 )
) int_b1 (
    .clk0       ( ACLK ),
    .address0   ( int_b1_address0 ),
    .ce0        ( int_b1_ce0 ),
    .we0        ( {4{1'b0}} ),
    .d0         ( {32{1'b0}} ),
    .q0         ( int_b1_q0 ),
    .clk1       ( ACLK ),
    .address1   ( int_b1_address1 ),
    .ce1        ( int_b1_ce1 ),
    .we1        ( int_b1_be1 ),
    .d1         ( int_b1_d1 ),
    .q1         ( int_b1_q1 )
);
// int_b2
snn_top_control_s_axi_ram #(
    .MEM_STYLE  ( "auto" ),
    .MEM_TYPE   ( "2P" ),
    .BYTE_WIDTH ( 8 ),
    .WIDTH      ( 32 ),
    .BYTES      ( 4 ),
    .DEPTH      ( 32 )
) int_b2 (
    .clk0       ( ACLK ),
    .address0   ( int_b2_address0 ),
    .ce0        ( int_b2_ce0 ),
    .we0        ( {4{1'b0}} ),
    .d0         ( {32{1'b0}} ),
    .q0         ( int_b2_q0 ),
    .clk1       ( ACLK ),
    .address1   ( int_b2_address1 ),
    .ce1        ( int_b2_ce1 ),
    .we1        ( int_b2_be1 ),
    .d1         ( int_b2_d1 ),
    .q1         ( int_b2_q1 )
);
// int_b3
snn_top_control_s_axi_ram #(
    .MEM_STYLE  ( "auto" ),
    .MEM_TYPE   ( "2P" ),
    .BYTE_WIDTH ( 8 ),
    .WIDTH      ( 32 ),
    .BYTES      ( 4 ),
    .DEPTH      ( 32 )
) int_b3 (
    .clk0       ( ACLK ),
    .address0   ( int_b3_address0 ),
    .ce0        ( int_b3_ce0 ),
    .we0        ( {4{1'b0}} ),
    .d0         ( {32{1'b0}} ),
    .q0         ( int_b3_q0 ),
    .clk1       ( ACLK ),
    .address1   ( int_b3_address1 ),
    .ce1        ( int_b3_ce1 ),
    .we1        ( int_b3_be1 ),
    .d1         ( int_b3_d1 ),
    .q1         ( int_b3_q1 )
);
// int_spikes
snn_top_control_s_axi_ram #(
    .MEM_STYLE  ( "auto" ),
    .MEM_TYPE   ( "S2P" ),
    .BYTE_WIDTH ( 8 ),
    .WIDTH      ( 32 ),
    .BYTES      ( 4 ),
    .DEPTH      ( 4 )
) int_spikes (
    .clk0       ( ACLK ),
    .address0   ( int_spikes_address0 ),
    .ce0        ( int_spikes_ce0 ),
    .we0        ( int_spikes_be0 ),
    .d0         ( int_spikes_d0 ),
    .q0         (  ),
    .clk1       ( ACLK ),
    .address1   ( int_spikes_address1 ),
    .ce1        ( int_spikes_ce1 ),
    .we1        ( {4{1'b0}} ),
    .d1         ( {32{1'b0}} ),
    .q1         ( int_spikes_q1 )
);
// int_wfc
snn_top_control_s_axi_ram #(
    .MEM_STYLE  ( "auto" ),
    .MEM_TYPE   ( "2P" ),
    .BYTE_WIDTH ( 8 ),
    .WIDTH      ( 32 ),
    .BYTES      ( 4 ),
    .DEPTH      ( 480 )
) int_wfc (
    .clk0       ( ACLK ),
    .address0   ( int_wfc_address0 ),
    .ce0        ( int_wfc_ce0 ),
    .we0        ( {4{1'b0}} ),
    .d0         ( {16{1'b0}} ),
    .q0         ( int_wfc_q0 ),
    .clk1       ( ACLK ),
    .address1   ( int_wfc_address1 ),
    .ce1        ( int_wfc_ce1 ),
    .we1        ( int_wfc_be1 ),
    .d1         ( int_wfc_d1 ),
    .q1         ( int_wfc_q1 )
);
// int_x
snn_top_control_s_axi_ram #(
    .MEM_STYLE  ( "auto" ),
    .MEM_TYPE   ( "2P" ),
    .BYTE_WIDTH ( 8 ),
    .WIDTH      ( 32 ),
    .BYTES      ( 4 ),
    .DEPTH      ( 624 )
) int_x (
    .clk0       ( ACLK ),
    .address0   ( int_x_address0 ),
    .ce0        ( int_x_ce0 ),
    .we0        ( {4{1'b0}} ),
    .d0         ( {8{1'b0}} ),
    .q0         ( int_x_q0 ),
    .clk1       ( ACLK ),
    .address1   ( int_x_address1 ),
    .ce1        ( int_x_ce1 ),
    .we1        ( int_x_be1 ),
    .d1         ( int_x_d1 ),
    .q1         ( int_x_q1 )
);
// int_w1
snn_top_control_s_axi_ram #(
    .MEM_STYLE  ( "auto" ),
    .MEM_TYPE   ( "2P" ),
    .BYTE_WIDTH ( 8 ),
    .WIDTH      ( 32 ),
    .BYTES      ( 4 ),
    .DEPTH      ( 1008 )
) int_w1 (
    .clk0       ( ACLK ),
    .address0   ( int_w1_address0 ),
    .ce0        ( int_w1_ce0 ),
    .we0        ( {4{1'b0}} ),
    .d0         ( {16{1'b0}} ),
    .q0         ( int_w1_q0 ),
    .clk1       ( ACLK ),
    .address1   ( int_w1_address1 ),
    .ce1        ( int_w1_ce1 ),
    .we1        ( int_w1_be1 ),
    .d1         ( int_w1_d1 ),
    .q1         ( int_w1_q1 )
);
// int_w2
snn_top_control_s_axi_ram #(
    .MEM_STYLE  ( "auto" ),
    .MEM_TYPE   ( "2P" ),
    .BYTE_WIDTH ( 8 ),
    .WIDTH      ( 32 ),
    .BYTES      ( 4 ),
    .DEPTH      ( 2688 )
) int_w2 (
    .clk0       ( ACLK ),
    .address0   ( int_w2_address0 ),
    .ce0        ( int_w2_ce0 ),
    .we0        ( {4{1'b0}} ),
    .d0         ( {16{1'b0}} ),
    .q0         ( int_w2_q0 ),
    .clk1       ( ACLK ),
    .address1   ( int_w2_address1 ),
    .ce1        ( int_w2_ce1 ),
    .we1        ( int_w2_be1 ),
    .d1         ( int_w2_d1 ),
    .q1         ( int_w2_q1 )
);
// int_w3
snn_top_control_s_axi_ram #(
    .MEM_STYLE  ( "auto" ),
    .MEM_TYPE   ( "2P" ),
    .BYTE_WIDTH ( 8 ),
    .WIDTH      ( 32 ),
    .BYTES      ( 4 ),
    .DEPTH      ( 3584 )
) int_w3 (
    .clk0       ( ACLK ),
    .address0   ( int_w3_address0 ),
    .ce0        ( int_w3_ce0 ),
    .we0        ( {4{1'b0}} ),
    .d0         ( {16{1'b0}} ),
    .q0         ( int_w3_q0 ),
    .clk1       ( ACLK ),
    .address1   ( int_w3_address1 ),
    .ce1        ( int_w3_ce1 ),
    .we1        ( int_w3_be1 ),
    .d1         ( int_w3_d1 ),
    .q1         ( int_w3_q1 )
);


//------------------------AXI write fsm------------------
assign AWREADY = (wstate == WRIDLE);
assign WREADY  = (wstate == WRDATA) && (!ar_hs);
assign BVALID  = (wstate == WRRESP);
assign BRESP   = 2'b00;  // OKAY
assign wmask   = { {8{WSTRB[3]}}, {8{WSTRB[2]}}, {8{WSTRB[1]}}, {8{WSTRB[0]}} };
assign aw_hs   = AWVALID & AWREADY;
assign w_hs    = WVALID & WREADY;

// wstate
always @(posedge ACLK) begin
    if (ARESET)
        wstate <= WRRESET;
    else if (ACLK_EN)
        wstate <= wnext;
end

// wnext
always @(*) begin
    case (wstate)
        WRIDLE:
            if (AWVALID)
                wnext = WRDATA;
            else
                wnext = WRIDLE;
        WRDATA:
            if (w_hs)
                wnext = WRRESP;
            else
                wnext = WRDATA;
        WRRESP:
            if (BREADY & BVALID)
                wnext = WRIDLE;
            else
                wnext = WRRESP;
        default:
            wnext = WRIDLE;
    endcase
end

// waddr
always @(posedge ACLK) begin
    if (ACLK_EN) begin
        if (aw_hs)
            waddr <= {AWADDR[ADDR_BITS-1:2], {2{1'b0}}};
    end
end

//------------------------AXI read fsm-------------------
assign ARREADY = (rstate == RDIDLE);
assign RDATA   = rdata;
assign RRESP   = 2'b00;  // OKAY
assign RVALID  = (rstate == RDDATA) & !int_bfc_read & !int_scores_read & !int_b1_read & !int_b2_read & !int_b3_read & !int_spikes_read & !int_wfc_read & !int_x_read & !int_w1_read & !int_w2_read & !int_w3_read;
assign ar_hs   = ARVALID & ARREADY;
assign raddr   = ARADDR[ADDR_BITS-1:0];

// rstate
always @(posedge ACLK) begin
    if (ARESET)
        rstate <= RDRESET;
    else if (ACLK_EN)
        rstate <= rnext;
end

// rnext
always @(*) begin
    case (rstate)
        RDIDLE:
            if (ARVALID)
                rnext = RDDATA;
            else
                rnext = RDIDLE;
        RDDATA:
            if (RREADY & RVALID)
                rnext = RDIDLE;
            else
                rnext = RDDATA;
        default:
            rnext = RDIDLE;
    endcase
end

// rdata
always @(posedge ACLK) begin
    if (ACLK_EN) begin
        if (ar_hs) begin
            rdata <= 'b0;
            case (raddr)
                ADDR_AP_CTRL: begin
                    rdata[0] <= int_ap_start;
                    rdata[1] <= int_task_ap_done;
                    rdata[2] <= int_ap_idle;
                    rdata[3] <= int_ap_ready;
                    rdata[7] <= int_auto_restart;
                    rdata[9] <= int_interrupt;
                end
                ADDR_GIE: begin
                    rdata <= int_gie;
                end
                ADDR_IER: begin
                    rdata <= int_ier;
                end
                ADDR_ISR: begin
                    rdata <= int_isr;
                end
                ADDR_SHIFT1_DATA_0: begin
                    rdata <= int_shift1[31:0];
                end
                ADDR_TH1_DATA_0: begin
                    rdata <= int_th1[31:0];
                end
                ADDR_SHIFT2_DATA_0: begin
                    rdata <= int_shift2[31:0];
                end
                ADDR_TH2_DATA_0: begin
                    rdata <= int_th2[31:0];
                end
                ADDR_SHIFT3_DATA_0: begin
                    rdata <= int_shift3[31:0];
                end
                ADDR_TH3_DATA_0: begin
                    rdata <= int_th3[31:0];
                end
                ADDR_PRED_R_DATA_0: begin
                    rdata <= int_pred_r[31:0];
                end
                ADDR_PRED_R_CTRL: begin
                    rdata[0] <= int_pred_r_ap_vld;
                end
            endcase
        end
        else if (int_bfc_read) begin
            rdata <= int_bfc_q1;
        end
        else if (int_scores_read) begin
            rdata <= int_scores_q1;
        end
        else if (int_b1_read) begin
            rdata <= int_b1_q1;
        end
        else if (int_b2_read) begin
            rdata <= int_b2_q1;
        end
        else if (int_b3_read) begin
            rdata <= int_b3_q1;
        end
        else if (int_spikes_read) begin
            rdata <= int_spikes_q1;
        end
        else if (int_wfc_read) begin
            rdata <= int_wfc_q1;
        end
        else if (int_x_read) begin
            rdata <= int_x_q1;
        end
        else if (int_w1_read) begin
            rdata <= int_w1_q1;
        end
        else if (int_w2_read) begin
            rdata <= int_w2_q1;
        end
        else if (int_w3_read) begin
            rdata <= int_w3_q1;
        end
    end
end


//------------------------Register logic-----------------
assign interrupt         = int_interrupt;
assign ap_start          = int_ap_start;
assign task_ap_done      = (ap_done && !auto_restart_status) || auto_restart_done;
assign task_ap_ready     = ap_ready && !int_auto_restart;
assign auto_restart_done = auto_restart_status && (ap_idle && !int_ap_idle);
assign shift1            = int_shift1;
assign th1               = int_th1;
assign shift2            = int_shift2;
assign th2               = int_th2;
assign shift3            = int_shift3;
assign th3               = int_th3;
// int_interrupt
always @(posedge ACLK) begin
    if (ARESET)
        int_interrupt <= 1'b0;
    else if (ACLK_EN) begin
        if (int_gie && (|int_isr))
            int_interrupt <= 1'b1;
        else
            int_interrupt <= 1'b0;
    end
end

// int_ap_start
always @(posedge ACLK) begin
    if (ARESET)
        int_ap_start <= 1'b0;
    else if (ACLK_EN) begin
        if (w_hs && waddr == ADDR_AP_CTRL && WSTRB[0] && WDATA[0])
            int_ap_start <= 1'b1;
        else if (ap_ready)
            int_ap_start <= int_auto_restart; // clear on handshake/auto restart
    end
end

// int_ap_done
always @(posedge ACLK) begin
    if (ARESET)
        int_ap_done <= 1'b0;
    else if (ACLK_EN) begin
            int_ap_done <= ap_done;
    end
end

// int_task_ap_done
always @(posedge ACLK) begin
    if (ARESET)
        int_task_ap_done <= 1'b0;
    else if (ACLK_EN) begin
        if (task_ap_done)
            int_task_ap_done <= 1'b1;
        else if (ar_hs && raddr == ADDR_AP_CTRL)
            int_task_ap_done <= 1'b0; // clear on read
    end
end

// int_ap_idle
always @(posedge ACLK) begin
    if (ARESET)
        int_ap_idle <= 1'b0;
    else if (ACLK_EN) begin
            int_ap_idle <= ap_idle;
    end
end

// int_ap_ready
always @(posedge ACLK) begin
    if (ARESET)
        int_ap_ready <= 1'b0;
    else if (ACLK_EN) begin
        if (task_ap_ready)
            int_ap_ready <= 1'b1;
        else if (ar_hs && raddr == ADDR_AP_CTRL)
            int_ap_ready <= 1'b0;
    end
end

// int_auto_restart
always @(posedge ACLK) begin
    if (ARESET)
        int_auto_restart <= 1'b0;
    else if (ACLK_EN) begin
        if (w_hs && waddr == ADDR_AP_CTRL && WSTRB[0])
            int_auto_restart <= WDATA[7];
    end
end

// auto_restart_status
always @(posedge ACLK) begin
    if (ARESET)
        auto_restart_status <= 1'b0;
    else if (ACLK_EN) begin
        if (int_auto_restart)
            auto_restart_status <= 1'b1;
        else if (ap_idle)
            auto_restart_status <= 1'b0;
    end
end

// int_gie
always @(posedge ACLK) begin
    if (ARESET)
        int_gie <= 1'b0;
    else if (ACLK_EN) begin
        if (w_hs && waddr == ADDR_GIE && WSTRB[0])
            int_gie <= WDATA[0];
    end
end

// int_ier
always @(posedge ACLK) begin
    if (ARESET)
        int_ier <= 1'b0;
    else if (ACLK_EN) begin
        if (w_hs && waddr == ADDR_IER && WSTRB[0])
            int_ier <= WDATA[1:0];
    end
end

// int_isr[0]
always @(posedge ACLK) begin
    if (ARESET)
        int_isr[0] <= 1'b0;
    else if (ACLK_EN) begin
        if (int_ier[0] & ap_done)
            int_isr[0] <= 1'b1;
        else if (w_hs && waddr == ADDR_ISR && WSTRB[0])
            int_isr[0] <= int_isr[0] ^ WDATA[0]; // toggle on write
    end
end

// int_isr[1]
always @(posedge ACLK) begin
    if (ARESET)
        int_isr[1] <= 1'b0;
    else if (ACLK_EN) begin
        if (int_ier[1] & ap_ready)
            int_isr[1] <= 1'b1;
        else if (w_hs && waddr == ADDR_ISR && WSTRB[0])
            int_isr[1] <= int_isr[1] ^ WDATA[1]; // toggle on write
    end
end

// int_shift1[31:0]
always @(posedge ACLK) begin
    if (ARESET)
        int_shift1[31:0] <= 0;
    else if (ACLK_EN) begin
        if (w_hs && waddr == ADDR_SHIFT1_DATA_0)
            int_shift1[31:0] <= (WDATA[31:0] & wmask) | (int_shift1[31:0] & ~wmask);
    end
end

// int_th1[31:0]
always @(posedge ACLK) begin
    if (ARESET)
        int_th1[31:0] <= 0;
    else if (ACLK_EN) begin
        if (w_hs && waddr == ADDR_TH1_DATA_0)
            int_th1[31:0] <= (WDATA[31:0] & wmask) | (int_th1[31:0] & ~wmask);
    end
end

// int_shift2[31:0]
always @(posedge ACLK) begin
    if (ARESET)
        int_shift2[31:0] <= 0;
    else if (ACLK_EN) begin
        if (w_hs && waddr == ADDR_SHIFT2_DATA_0)
            int_shift2[31:0] <= (WDATA[31:0] & wmask) | (int_shift2[31:0] & ~wmask);
    end
end

// int_th2[31:0]
always @(posedge ACLK) begin
    if (ARESET)
        int_th2[31:0] <= 0;
    else if (ACLK_EN) begin
        if (w_hs && waddr == ADDR_TH2_DATA_0)
            int_th2[31:0] <= (WDATA[31:0] & wmask) | (int_th2[31:0] & ~wmask);
    end
end

// int_shift3[31:0]
always @(posedge ACLK) begin
    if (ARESET)
        int_shift3[31:0] <= 0;
    else if (ACLK_EN) begin
        if (w_hs && waddr == ADDR_SHIFT3_DATA_0)
            int_shift3[31:0] <= (WDATA[31:0] & wmask) | (int_shift3[31:0] & ~wmask);
    end
end

// int_th3[31:0]
always @(posedge ACLK) begin
    if (ARESET)
        int_th3[31:0] <= 0;
    else if (ACLK_EN) begin
        if (w_hs && waddr == ADDR_TH3_DATA_0)
            int_th3[31:0] <= (WDATA[31:0] & wmask) | (int_th3[31:0] & ~wmask);
    end
end

// int_pred_r
always @(posedge ACLK) begin
    if (ARESET)
        int_pred_r <= 0;
    else if (ACLK_EN) begin
        if (pred_r_ap_vld)
            int_pred_r <= pred_r;
    end
end

// int_pred_r_ap_vld
always @(posedge ACLK) begin
    if (ARESET)
        int_pred_r_ap_vld <= 1'b0;
    else if (ACLK_EN) begin
        if (pred_r_ap_vld)
            int_pred_r_ap_vld <= 1'b1;
        else if (ar_hs && raddr == ADDR_PRED_R_CTRL)
            int_pred_r_ap_vld <= 1'b0; // clear on read
    end
end

//synthesis translate_off
always @(posedge ACLK) begin
    if (ACLK_EN) begin
        if (int_gie & ~int_isr[0] & int_ier[0] & ap_done)
            $display ("// Interrupt Monitor : interrupt for ap_done detected @ \"%0t\"", $time);
        if (int_gie & ~int_isr[1] & int_ier[1] & ap_ready)
            $display ("// Interrupt Monitor : interrupt for ap_ready detected @ \"%0t\"", $time);
    end
end
//synthesis translate_on

//------------------------Memory logic-------------------
// bfc
assign int_bfc_address0    = bfc_address0;
assign int_bfc_ce0         = bfc_ce0;
assign bfc_q0              = int_bfc_q0;
assign int_bfc_address1    = ar_hs ? raddr[4:2] : waddr[4:2];
assign int_bfc_ce1         = ar_hs | (int_bfc_write & WVALID);
assign int_bfc_we1         = int_bfc_write & w_hs;
assign int_bfc_be1         = int_bfc_we1 ? WSTRB : 4'd0;
assign int_bfc_d1          = WDATA;
// scores
assign int_scores_address0 = scores_address0;
assign int_scores_ce0      = scores_ce0;
assign int_scores_be0      = {4{scores_we0}};
assign int_scores_d0       = scores_d0;
assign int_scores_address1 = raddr[4 : 2];
assign int_scores_ce1      = ar_hs;
// b1
assign int_b1_address0     = b1_address0;
assign int_b1_ce0          = b1_ce0;
assign b1_q0               = int_b1_q0;
assign int_b1_address1     = ar_hs ? raddr[6:2] : waddr[6:2];
assign int_b1_ce1          = ar_hs | (int_b1_write & WVALID);
assign int_b1_we1          = int_b1_write & w_hs;
assign int_b1_be1          = int_b1_we1 ? WSTRB : 4'd0;
assign int_b1_d1           = WDATA;
// b2
assign int_b2_address0     = b2_address0;
assign int_b2_ce0          = b2_ce0;
assign b2_q0               = int_b2_q0;
assign int_b2_address1     = ar_hs ? raddr[6:2] : waddr[6:2];
assign int_b2_ce1          = ar_hs | (int_b2_write & WVALID);
assign int_b2_we1          = int_b2_write & w_hs;
assign int_b2_be1          = int_b2_we1 ? WSTRB : 4'd0;
assign int_b2_d1           = WDATA;
// b3
assign int_b3_address0     = b3_address0;
assign int_b3_ce0          = b3_ce0;
assign b3_q0               = int_b3_q0;
assign int_b3_address1     = ar_hs ? raddr[6:2] : waddr[6:2];
assign int_b3_ce1          = ar_hs | (int_b3_write & WVALID);
assign int_b3_we1          = int_b3_write & w_hs;
assign int_b3_be1          = int_b3_we1 ? WSTRB : 4'd0;
assign int_b3_d1           = WDATA;
// spikes
assign int_spikes_address0 = spikes_address0;
assign int_spikes_ce0      = spikes_ce0;
assign int_spikes_be0      = {4{spikes_we0}};
assign int_spikes_d0       = spikes_d0;
assign int_spikes_address1 = raddr[3 : 2];
assign int_spikes_ce1      = ar_hs;
// wfc
assign int_wfc_address0    = wfc_address0 >> 1;
assign int_wfc_ce0         = wfc_ce0;
assign wfc_q0              = int_wfc_q0 >> (int_wfc_shift0 * 16);
assign int_wfc_address1    = ar_hs ? raddr[10:2] : waddr[10:2];
assign int_wfc_ce1         = ar_hs | (int_wfc_write & WVALID);
assign int_wfc_we1         = int_wfc_write & w_hs;
assign int_wfc_be1         = int_wfc_we1 ? WSTRB : 4'd0;
assign int_wfc_d1          = WDATA;
assign wfc_shift0          = wfc_address0[0:0];
// x
assign int_x_address0      = x_address0 >> 2;
assign int_x_ce0           = x_ce0;
assign x_q0                = int_x_q0 >> (int_x_shift0 * 8);
assign int_x_address1      = ar_hs ? raddr[11:2] : waddr[11:2];
assign int_x_ce1           = ar_hs | (int_x_write & WVALID);
assign int_x_we1           = int_x_write & w_hs;
assign int_x_be1           = int_x_we1 ? WSTRB : 4'd0;
assign int_x_d1            = WDATA;
assign x_shift0            = x_address0[1:0];
// w1
assign int_w1_address0     = w1_address0 >> 1;
assign int_w1_ce0          = w1_ce0;
assign w1_q0               = int_w1_q0 >> (int_w1_shift0 * 16);
assign int_w1_address1     = ar_hs ? raddr[11:2] : waddr[11:2];
assign int_w1_ce1          = ar_hs | (int_w1_write & WVALID);
assign int_w1_we1          = int_w1_write & w_hs;
assign int_w1_be1          = int_w1_we1 ? WSTRB : 4'd0;
assign int_w1_d1           = WDATA;
assign w1_shift0           = w1_address0[0:0];
// w2
assign int_w2_address0     = w2_address0 >> 1;
assign int_w2_ce0          = w2_ce0;
assign w2_q0               = int_w2_q0 >> (int_w2_shift0 * 16);
assign int_w2_address1     = ar_hs ? raddr[13:2] : waddr[13:2];
assign int_w2_ce1          = ar_hs | (int_w2_write & WVALID);
assign int_w2_we1          = int_w2_write & w_hs;
assign int_w2_be1          = int_w2_we1 ? WSTRB : 4'd0;
assign int_w2_d1           = WDATA;
assign w2_shift0           = w2_address0[0:0];
// w3
assign int_w3_address0     = w3_address0 >> 1;
assign int_w3_ce0          = w3_ce0;
assign w3_q0               = int_w3_q0 >> (int_w3_shift0 * 16);
assign int_w3_address1     = ar_hs ? raddr[13:2] : waddr[13:2];
assign int_w3_ce1          = ar_hs | (int_w3_write & WVALID);
assign int_w3_we1          = int_w3_write & w_hs;
assign int_w3_be1          = int_w3_we1 ? WSTRB : 4'd0;
assign int_w3_d1           = WDATA;
assign w3_shift0           = w3_address0[0:0];
// int_bfc_read
always @(posedge ACLK) begin
    if (ARESET)
        int_bfc_read <= 1'b0;
    else if (ACLK_EN) begin
        if (ar_hs && raddr >= ADDR_BFC_BASE && raddr <= ADDR_BFC_HIGH)
            int_bfc_read <= 1'b1;
        else
            int_bfc_read <= 1'b0;
    end
end

// int_bfc_write
always @(posedge ACLK) begin
    if (ARESET)
        int_bfc_write <= 1'b0;
    else if (ACLK_EN) begin
        if (aw_hs && AWADDR[ADDR_BITS-1:0] >= ADDR_BFC_BASE && AWADDR[ADDR_BITS-1:0] <= ADDR_BFC_HIGH)
            int_bfc_write <= 1'b1;
        else if (w_hs)
            int_bfc_write <= 1'b0;
    end
end

// int_scores_read
always @(posedge ACLK) begin
    if (ARESET)
        int_scores_read <= 1'b0;
    else if (ACLK_EN) begin
        if (ar_hs && raddr >= ADDR_SCORES_BASE && raddr <= ADDR_SCORES_HIGH)
            int_scores_read <= 1'b1;
        else
            int_scores_read <= 1'b0;
    end
end

// int_b1_read
always @(posedge ACLK) begin
    if (ARESET)
        int_b1_read <= 1'b0;
    else if (ACLK_EN) begin
        if (ar_hs && raddr >= ADDR_B1_BASE && raddr <= ADDR_B1_HIGH)
            int_b1_read <= 1'b1;
        else
            int_b1_read <= 1'b0;
    end
end

// int_b1_write
always @(posedge ACLK) begin
    if (ARESET)
        int_b1_write <= 1'b0;
    else if (ACLK_EN) begin
        if (aw_hs && AWADDR[ADDR_BITS-1:0] >= ADDR_B1_BASE && AWADDR[ADDR_BITS-1:0] <= ADDR_B1_HIGH)
            int_b1_write <= 1'b1;
        else if (w_hs)
            int_b1_write <= 1'b0;
    end
end

// int_b2_read
always @(posedge ACLK) begin
    if (ARESET)
        int_b2_read <= 1'b0;
    else if (ACLK_EN) begin
        if (ar_hs && raddr >= ADDR_B2_BASE && raddr <= ADDR_B2_HIGH)
            int_b2_read <= 1'b1;
        else
            int_b2_read <= 1'b0;
    end
end

// int_b2_write
always @(posedge ACLK) begin
    if (ARESET)
        int_b2_write <= 1'b0;
    else if (ACLK_EN) begin
        if (aw_hs && AWADDR[ADDR_BITS-1:0] >= ADDR_B2_BASE && AWADDR[ADDR_BITS-1:0] <= ADDR_B2_HIGH)
            int_b2_write <= 1'b1;
        else if (w_hs)
            int_b2_write <= 1'b0;
    end
end

// int_b3_read
always @(posedge ACLK) begin
    if (ARESET)
        int_b3_read <= 1'b0;
    else if (ACLK_EN) begin
        if (ar_hs && raddr >= ADDR_B3_BASE && raddr <= ADDR_B3_HIGH)
            int_b3_read <= 1'b1;
        else
            int_b3_read <= 1'b0;
    end
end

// int_b3_write
always @(posedge ACLK) begin
    if (ARESET)
        int_b3_write <= 1'b0;
    else if (ACLK_EN) begin
        if (aw_hs && AWADDR[ADDR_BITS-1:0] >= ADDR_B3_BASE && AWADDR[ADDR_BITS-1:0] <= ADDR_B3_HIGH)
            int_b3_write <= 1'b1;
        else if (w_hs)
            int_b3_write <= 1'b0;
    end
end

// int_spikes_read
always @(posedge ACLK) begin
    if (ARESET)
        int_spikes_read <= 1'b0;
    else if (ACLK_EN) begin
        if (ar_hs && raddr >= ADDR_SPIKES_BASE && raddr <= ADDR_SPIKES_HIGH)
            int_spikes_read <= 1'b1;
        else
            int_spikes_read <= 1'b0;
    end
end

// int_wfc_read
always @(posedge ACLK) begin
    if (ARESET)
        int_wfc_read <= 1'b0;
    else if (ACLK_EN) begin
        if (ar_hs && raddr >= ADDR_WFC_BASE && raddr <= ADDR_WFC_HIGH)
            int_wfc_read <= 1'b1;
        else
            int_wfc_read <= 1'b0;
    end
end

// int_wfc_write
always @(posedge ACLK) begin
    if (ARESET)
        int_wfc_write <= 1'b0;
    else if (ACLK_EN) begin
        if (aw_hs && AWADDR[ADDR_BITS-1:0] >= ADDR_WFC_BASE && AWADDR[ADDR_BITS-1:0] <= ADDR_WFC_HIGH)
            int_wfc_write <= 1'b1;
        else if (w_hs)
            int_wfc_write <= 1'b0;
    end
end

// int_wfc_shift0
always @(posedge ACLK) begin
    if (ARESET)
        int_wfc_shift0 <= 1'd0;
    else if (ACLK_EN) begin
        if (wfc_ce0)
            int_wfc_shift0 <= wfc_shift0;
    end
end

// int_x_read
always @(posedge ACLK) begin
    if (ARESET)
        int_x_read <= 1'b0;
    else if (ACLK_EN) begin
        if (ar_hs && raddr >= ADDR_X_BASE && raddr <= ADDR_X_HIGH)
            int_x_read <= 1'b1;
        else
            int_x_read <= 1'b0;
    end
end

// int_x_write
always @(posedge ACLK) begin
    if (ARESET)
        int_x_write <= 1'b0;
    else if (ACLK_EN) begin
        if (aw_hs && AWADDR[ADDR_BITS-1:0] >= ADDR_X_BASE && AWADDR[ADDR_BITS-1:0] <= ADDR_X_HIGH)
            int_x_write <= 1'b1;
        else if (w_hs)
            int_x_write <= 1'b0;
    end
end

// int_x_shift0
always @(posedge ACLK) begin
    if (ARESET)
        int_x_shift0 <= 2'd0;
    else if (ACLK_EN) begin
        if (x_ce0)
            int_x_shift0 <= x_shift0;
    end
end

// int_w1_read
always @(posedge ACLK) begin
    if (ARESET)
        int_w1_read <= 1'b0;
    else if (ACLK_EN) begin
        if (ar_hs && raddr >= ADDR_W1_BASE && raddr <= ADDR_W1_HIGH)
            int_w1_read <= 1'b1;
        else
            int_w1_read <= 1'b0;
    end
end

// int_w1_write
always @(posedge ACLK) begin
    if (ARESET)
        int_w1_write <= 1'b0;
    else if (ACLK_EN) begin
        if (aw_hs && AWADDR[ADDR_BITS-1:0] >= ADDR_W1_BASE && AWADDR[ADDR_BITS-1:0] <= ADDR_W1_HIGH)
            int_w1_write <= 1'b1;
        else if (w_hs)
            int_w1_write <= 1'b0;
    end
end

// int_w1_shift0
always @(posedge ACLK) begin
    if (ARESET)
        int_w1_shift0 <= 1'd0;
    else if (ACLK_EN) begin
        if (w1_ce0)
            int_w1_shift0 <= w1_shift0;
    end
end

// int_w2_read
always @(posedge ACLK) begin
    if (ARESET)
        int_w2_read <= 1'b0;
    else if (ACLK_EN) begin
        if (ar_hs && raddr >= ADDR_W2_BASE && raddr <= ADDR_W2_HIGH)
            int_w2_read <= 1'b1;
        else
            int_w2_read <= 1'b0;
    end
end

// int_w2_write
always @(posedge ACLK) begin
    if (ARESET)
        int_w2_write <= 1'b0;
    else if (ACLK_EN) begin
        if (aw_hs && AWADDR[ADDR_BITS-1:0] >= ADDR_W2_BASE && AWADDR[ADDR_BITS-1:0] <= ADDR_W2_HIGH)
            int_w2_write <= 1'b1;
        else if (w_hs)
            int_w2_write <= 1'b0;
    end
end

// int_w2_shift0
always @(posedge ACLK) begin
    if (ARESET)
        int_w2_shift0 <= 1'd0;
    else if (ACLK_EN) begin
        if (w2_ce0)
            int_w2_shift0 <= w2_shift0;
    end
end

// int_w3_read
always @(posedge ACLK) begin
    if (ARESET)
        int_w3_read <= 1'b0;
    else if (ACLK_EN) begin
        if (ar_hs && raddr >= ADDR_W3_BASE && raddr <= ADDR_W3_HIGH)
            int_w3_read <= 1'b1;
        else
            int_w3_read <= 1'b0;
    end
end

// int_w3_write
always @(posedge ACLK) begin
    if (ARESET)
        int_w3_write <= 1'b0;
    else if (ACLK_EN) begin
        if (aw_hs && AWADDR[ADDR_BITS-1:0] >= ADDR_W3_BASE && AWADDR[ADDR_BITS-1:0] <= ADDR_W3_HIGH)
            int_w3_write <= 1'b1;
        else if (w_hs)
            int_w3_write <= 1'b0;
    end
end

// int_w3_shift0
always @(posedge ACLK) begin
    if (ARESET)
        int_w3_shift0 <= 1'd0;
    else if (ACLK_EN) begin
        if (w3_ce0)
            int_w3_shift0 <= w3_shift0;
    end
end


endmodule


`timescale 1ns/1ps

(* DowngradeIPIdentifiedWarnings="yes" *)
module snn_top_control_s_axi_ram
#(parameter
    MEM_STYLE  = "auto",
    MEM_TYPE   = "S2P",
    BYTE_WIDTH = 8,
    WIDTH  = 32,
    DEPTH  = 256,
    BYTES  = 4,
    AWIDTH = log2(DEPTH)
) (
    input  wire              clk0,
    input  wire [AWIDTH-1:0] address0,
    input  wire              ce0,
    input  wire [BYTES-1:0]  we0,
    input  wire [WIDTH-1:0]  d0,
    output reg  [WIDTH-1:0]  q0,
    input  wire              clk1,
    input  wire [AWIDTH-1:0] address1,
    input  wire              ce1,
    input  wire [BYTES-1:0]  we1,
    input  wire [WIDTH-1:0]  d1,
    output reg  [WIDTH-1:0]  q1
);
//------------------------ Parameters -------------------
localparam
    PORT0 = (MEM_TYPE == "S2P") ? "WO" : ((MEM_TYPE == "2P") ? "RO" : "RW"),
    PORT1 = (MEM_TYPE == "S2P") ? "RO" : "RW";
//------------------------Local signal-------------------
(* ram_style = MEM_STYLE*)
reg  [WIDTH-1:0] mem[0:DEPTH-1];
wire re0, re1;
//------------------------Task and function--------------
function integer log2;
    input integer x;
    integer n, m;
begin
    n = 1;
    m = 2;
    while (m < x) begin
        n = n + 1;
        m = m * 2;
    end
    log2 = n;
end
endfunction
//------------------------Body---------------------------
generate
    if (MEM_STYLE == "hls_ultra" && PORT0 == "RW") begin
        assign re0 = ce0 & ~|we0;
    end else begin
        assign re0 = ce0;
    end
endgenerate

generate
    if (MEM_STYLE == "hls_ultra" && PORT1 == "RW") begin
        assign re1 = ce1 & ~|we1;
    end else begin
        assign re1 = ce1;
    end
endgenerate

// read port 0
generate if (PORT0 != "WO") begin
    always @(posedge clk0) begin
        if (re0) q0 <= mem[address0];
    end
end
endgenerate

// read port 1
generate if (PORT1 != "WO") begin
    always @(posedge clk1) begin
        if (re1) q1 <= mem[address1];
    end
end
endgenerate

integer i;
// write port 0
generate if (PORT0 != "RO") begin
    always @(posedge clk0) begin
        if (ce0)
        for (i = 0; i < BYTES; i = i + 1)
            if (we0[i])
                mem[address0][i*BYTE_WIDTH +: BYTE_WIDTH] <= d0[i*BYTE_WIDTH +: BYTE_WIDTH];
    end
end
endgenerate

// write port 1
generate if (PORT1 != "RO") begin
    always @(posedge clk1) begin
        if (ce1)
        for (i = 0; i < BYTES; i = i + 1)
            if (we1[i])
                mem[address1][i*BYTE_WIDTH +: BYTE_WIDTH] <= d1[i*BYTE_WIDTH +: BYTE_WIDTH];
    end
end
endgenerate

endmodule

