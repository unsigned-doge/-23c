#ifndef __FFT_H
#define __FFT_H
#include "main.h"

typedef struct
{
    float freq; // 频率
    float amp;  // 幅度
} FFT_OUT_Typedef;
typedef struct
{
    float freq;    // 频率
    float amp;     // 幅度
    uint8_t wave;  // 0:错误 1:正弦波 2:三角波
    uint16_t idx;  // 位于fft_out数组中的索引
    char name[10]; // 波形名称
} WAVE_Typedef;
extern FFT_OUT_Typedef fft_out[NPT / 2]; // FFT输出结构体数组

extern WAVE_Typedef wave_out[2]; // 波形输出结构体数组

void fft_calculate(void);
void fft_get_amp_freq_datas(void);
uint8_t fft_have_3rd_harmonic(WAVE_Typedef *wave_out);
void fft_get_wave(void);
uint32_t fft_filter(uint32_t data);
#endif
