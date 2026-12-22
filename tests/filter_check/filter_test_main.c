/*
 * filter_test_main.c  -  runs the C preprocessing (raw / FIR / IIR) on the ARM and prints hashes, to be
 * compared with Python (board_filter_test.py in this folder).
 *
 * No PL IP needed: any platform with the UART works (the FPGA does not even have to be programmed).
 * Files next to this one: ../../firmware/common/preprocess.h, filter_test_data.h
 * Terminal: 921600 baud. Save the whole output to a text file.
 */
#include <stdio.h>
#include <string.h>
#include "platform.h"
#include "xil_io.h"
#include "xil_types.h"
#include "xparameters.h"
#include "xuartps_hw.h"
#include "preprocess.h"
#include "filter_test_data.h"

#define UART_BASE   XPAR_XUARTPS_0_BASEADDR
#define GT_BASE     0xF8F00200U
#define GT_HZ       325000000ULL
static void gt_enable(void) { Xil_Out32(GT_BASE + 0x08U, Xil_In32(GT_BASE + 0x08U) | 1U); }
static u32  gt_low(void)    { return Xil_In32(GT_BASE); }

/* 32-bit FNV-1a over bytes */
static u32 fnv(const void *p, int bytes)
{
    const unsigned char *b = (const unsigned char *)p;
    u32 h = 0x811C9DC5U;
    for (int i = 0; i < bytes; i++) { h ^= b[i]; h *= 0x01000193U; }
    return h;
}

/* every line is also kept in memory: volatile ft_log can be read over JTAG (xsdb mrd) without the UART */
char ft_log[32768];
volatile unsigned ft_len = 0, ft_done = 0;

static int16_t raw[PP_MAX_N][PP_CH];
static int8_t out[PP_CH * PP_T];

int main(void)
{
    init_platform();
    gt_enable();
    static const char *fname[PP_NFILT] = { "raw", "fir", "iir" };

    while (1) {
        printf("\r\nFILTER TEST START\r\n");
        for (int r = 0; r < FT_N_REC; r++) {
            int n = FT_LEN[r];
            for (int f = 0; f < PP_NFILT; f++) {
                for (int i = 0; i < n; i++)
                    for (int c = 0; c < PP_CH; c++) raw[i][c] = FT_REC[r][i][c];

                u32 t0 = gt_low();
                int start = preprocess(raw, n, f, out);
                u32 us = (u32)(((u64)(gt_low() - t0) * 1000000ULL) / GT_HZ);

                /* pp_x holds the filtered samples [n][6] as int32; hash them as little-endian bytes */
                char line[160];
                snprintf(line, sizeof line, "FT,rec=%d,filter=%s,n=%d,start=%d,hash_x=%08x,hash_out=%08x,us=%u\n",
                         r, fname[f], n, start, (unsigned)fnv(pp_x, n * PP_CH * 4), (unsigned)fnv(out, PP_CH * PP_T),
                         (unsigned)us);
                printf("%s", line);
                if (ft_len + strlen(line) < sizeof ft_log) { strcpy(ft_log + ft_len, line); ft_len += strlen(line); }
            }
        }
        ft_done = 1;
        printf("FILTER TEST END\r\nsend any key to run again\r\n");
        while (!XUartPs_IsReceiveData(UART_BASE)) { }
        while (XUartPs_IsReceiveData(UART_BASE))
            (void)XUartPs_ReadReg(UART_BASE, XUARTPS_FIFO_OFFSET);
    }
}
