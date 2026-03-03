#include "main.h"
#include "fft.h"
#include "arm_math.h"
#include "arm_const_structs.h"
#include <stdio.h>
#include <usart.h>

float adc_sampling_rate = 1.4e6;
float data[NPT] = {0};            // 采样信号
float data_in[NPT * 2] = {0};     // 输入信号
float data_out[NPT / 2];          // 输出信号,原始数据
FFT_OUT_Typedef fft_out[NPT / 2]; // FFT输出结构体数组
WAVE_Typedef wave_out[2];
int abs(int x)
{
    return (x < 0) ? -x : x;
}
// 进行fft变换
void fft_calculate(void)
{

    for (int i = 0; i < NPT; i++)
    {
        data[i] = (float)(adc_buffer[i] / 4095. * 3.3);
    }
    for (int i = 0; i < NPT; i++)
    {
        data_in[i * 2] = data[i];
        data_in[i * 2 + 1] = 0;
    }
    arm_cfft_f32(&arm_cfft_sR_f32_len4096, data_in, 0, 1);
    arm_cmplx_mag_f32(data_in, data_out, NPT / 2);
    data_out[0] /= 2;
}
// 通过fft变换后的数组获取幅频特性数组
void fft_get_amp_freq_datas(void)
{
    for (int i = 0; i < NPT / 2; i++)
    {
        // 计算频率
        fft_out[i].freq = (float)i * adc_sampling_rate / NPT;
        // 计算幅度
        fft_out[i].amp = data_out[i] / (NPT / 2);
    }
    fft_out[0].amp = 0; // 直流分量置为0
    // for (int i = 0; i < NPT / 2; i++)
    //     serial1_printf("%f:%f\r\n", fft_out[i].amp, fft_out[i].freq);
}
// 存在三次谐波1 或 不存在三次谐波0 或 三次谐波与高频基波重叠0
uint8_t fft_have_3rd_harmonic(WAVE_Typedef *wave_out)
{
    float max = 0;
    // int idx;
    for (int i = (wave_out->idx * 3) - 5; i <= (wave_out->idx * 3) + 5; i++)
    {
        if (fft_out[i].amp > max)
        {
            max = fft_out[i].amp;
            // idx = i;
        }
    }
    // printf("base:%f\t3rd:freq:%.2f,amp:%f,idx:%d", wave_out->freq, fft_out[idx].freq, fft_out[idx].amp, idx);
    if (wave_out->amp > max * 5 && wave_out->amp < max * 15) // 9
    {
        // printf("\ttrue\r\n");

        return 1;
    }
    // printf("\tfalse\r\n");
    return 0;
}
// 是否存在五次谐波
uint8_t fft_have_5th_harmonic(WAVE_Typedef *wave_out)
{

    float max = 0;
    // int idx;
    for (int i = (wave_out->idx * 5) - 7; i <= (wave_out->idx * 5) + 7; i++)
    {
        if (fft_out[i].amp > max)
        {
            max = fft_out[i].amp;
            // idx = i;
        }
    }
    // printf("base:%f\t5rd:freq:%.2f,amp:%f,idx:%d", wave_out->freq, fft_out[idx].freq, fft_out[idx].amp, idx);
    if (wave_out->amp > max * 10 && wave_out->amp < max * 40) // 25
    {
        // printf("\ttrue\r\n");
        return 1;
    }
    // printf("\tfalse\r\n");
    return 0;
}
void fft_translate_wave_name(WAVE_Typedef *wave_out)
{
    if (wave_out->wave == 1)
    {
        sprintf(wave_out->name, "Sine");
    }
    else if (wave_out->wave == 2)
    {
        sprintf(wave_out->name, "Triangle");
    }
    else
    {
        sprintf(wave_out->name, "Error");
    }
}

// 获取波形信息
// 0:错误 1:正弦波 2:三角波
void fft_get_wave(void)
{
    // 找两个基波
    float max_amp = 0, second_amp = 0;
    int max_index = 0, second_max_index = 0;
    for (int i = 0; i < NPT / 2; i++)
    {
        if (fft_out[i].amp > max_amp)
        {
            max_amp = fft_out[i].amp;
            max_index = i;
        }
    }
    for (int i = 0; i < NPT / 2; i++)
    {
        if (max_amp > fft_out[i].amp && fft_out[i].amp > second_amp && (abs(i - max_index)) > 5)
        {
            // 确保第二大幅度与最大幅度间隔大于5个点
            second_amp = fft_out[i].amp;
            second_max_index = i;
        }
    }
    wave_out[0].freq = fft_out[max_index].freq;
    wave_out[0].amp = fft_out[max_index].amp;
    wave_out[0].idx = max_index;
    wave_out[0].wave = 1;
    wave_out[1].freq = fft_out[second_max_index].freq;
    wave_out[1].amp = fft_out[second_max_index].amp;
    wave_out[1].idx = second_max_index;
    wave_out[1].wave = 1;
    // 滤波取整频率
    wave_out[0].freq = fft_filter(wave_out[0].freq);
    wave_out[1].freq = fft_filter(wave_out[1].freq);

    memset(wave_out[0].name, 0, sizeof(wave_out[0].name));
    memset(wave_out[1].name, 0, sizeof(wave_out[1].name));

    // 将w0设为高频基波，w1设为低频基波
    WAVE_Typedef t;
    if (wave_out[0].freq < wave_out[1].freq)
    {
        t = wave_out[0];
        wave_out[0] = wave_out[1];
        wave_out[1] = t;
    }

    // // 判断波形类型
    // // 对于高频基波，出现3次谐波就是三角波
    // if (fft_have_3rd_harmonic(&wave_out[0]))
    //     wave_out[0].wave = 2; // 三角波
    // else
    //     wave_out[0].wave = 1; // 正弦波
    // // 对于低频基波，出现三次谐波就是三角波
    // // 若三次谐波重叠或者无三次谐波，判断五次谐波
    // if (fft_have_3rd_harmonic(&wave_out[1]))
    // {
    //     wave_out[1].wave = 2; // 三角波
    // }
    // else
    // {
    //     if (fft_have_5th_harmonic(&wave_out[1]))
    //         wave_out[1].wave = 2; // 三角波
    //     else
    //         wave_out[1].wave = 1; // 正弦波
    // }
    fft_translate_wave_name(&wave_out[0]);
    fft_translate_wave_name(&wave_out[1]);
}

uint32_t fft_filter(uint32_t data)
{
    uint32_t t1 = data + 1000;
    uint32_t t2 = t1 / 1000 * 1000 - t1 / 10000 * 10000;
    if (t2 < 3000)
    {
        data = (data + 1000) / 10000 * 10000; // 20000
    }
    else
    {
        data = data / 10000 * 10000 + 5000;
    }
    return data;
}
