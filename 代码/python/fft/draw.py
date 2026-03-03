import numpy as np
import matplotlib.pyplot as plt
import matplotlib
import os

# 设置中文字体
matplotlib.rcParams["font.sans-serif"] = [
    "SimHei",
    "Microsoft YaHei",
    "Arial Unicode MS",
]
matplotlib.rcParams["axes.unicode_minus"] = False


def read_draw_data(filename):
    """从文件中读取draw.txt数据，格式为 幅度:频率"""
    try:
        with open(filename, "r", encoding="utf-8") as f:
            amplitudes = []
            frequencies = []

            for line_num, line in enumerate(f, 1):
                line = line.strip()
                if not line or line.startswith("#"):  # 跳过空行和注释行
                    continue

                try:
                    if ":" in line:
                        # 分割幅度和频率
                        parts = line.split(":")
                        if len(parts) >= 2:
                            amplitude = float(parts[0].strip())
                            frequency = float(parts[1].strip())
                            amplitudes.append(amplitude)
                            frequencies.append(frequency)
                    else:
                        print(f"警告: 第{line_num}行格式不正确，跳过: {line}")

                except ValueError as e:
                    print(f"警告: 第{line_num}行数据转换失败，跳过: {line} (错误: {e})")
                    continue

            return np.array(frequencies), np.array(amplitudes)

    except FileNotFoundError:
        print(f"错误: 文件 {filename} 不存在")
        return None, None
    except Exception as e:
        print(f"错误: 读取文件时发生异常: {e}")
        return None, None


def find_peaks(frequencies, amplitudes, threshold_ratio=0.1):
    """找到峰值点"""
    if len(amplitudes) < 3:
        return []

    max_amp = np.max(amplitudes)
    threshold = max_amp * threshold_ratio
    peaks = []

    for i in range(1, len(amplitudes) - 1):
        # 检查是否为局部最大值且超过阈值
        if (
            amplitudes[i] > amplitudes[i - 1]
            and amplitudes[i] > amplitudes[i + 1]
            and amplitudes[i] > threshold
        ):
            peaks.append(i)

    return peaks


def find_valleys(frequencies, amplitudes, threshold_ratio=0.1):
    """找到谷值点"""
    if len(amplitudes) < 3:
        return []

    max_amp = np.max(amplitudes)
    min_amp = np.min(amplitudes)
    threshold = min_amp + (max_amp - min_amp) * threshold_ratio
    valleys = []

    for i in range(1, len(amplitudes) - 1):
        # 检查是否为局部最小值且低于阈值
        if (
            amplitudes[i] < amplitudes[i - 1]
            and amplitudes[i] < amplitudes[i + 1]
            and amplitudes[i] < threshold
        ):
            valleys.append(i)

    return valleys


def plot_amplitude_frequency_curve():
    """绘制幅度-频率曲线"""

    filename = "./datas/draw.txt"

    # 读取数据
    frequencies, amplitudes = read_draw_data(filename)

    if frequencies is None or amplitudes is None:
        print("无法读取数据，程序退出")
        return

    if len(frequencies) == 0:
        print("未读取到有效数据")
        return

    print(f"成功读取 {len(frequencies)} 个数据点")
    print(f"频率范围: {np.min(frequencies):.2f} ~ {np.max(frequencies):.2f}")
    print(f"幅度范围: {np.min(amplitudes):.3f} ~ {np.max(amplitudes):.3f}")

    # 对数据进行排序（按频率排序）
    sorted_indices = np.argsort(frequencies)
    frequencies_sorted = frequencies[sorted_indices]
    amplitudes_sorted = amplitudes[sorted_indices]  # 创建图形
    fig, ax = plt.subplots(figsize=(14, 10))

    # 绘制主曲线，线条为蓝色，数据点为红色
    (line,) = ax.plot(
        frequencies_sorted,
        amplitudes_sorted,
        "b-",
        linewidth=2,
        label="幅度-频率曲线",
        marker="o",
        markersize=4,
        markerfacecolor="red",
        markeredgecolor="black",
        markeredgewidth=0.5,
    )  # 找到峰值，降低阈值以确保找到至少3个峰值
    peak_indices = find_peaks(
        frequencies_sorted, amplitudes_sorted, threshold_ratio=0.05
    )

    # 如果峰值数量少于3个，进一步降低阈值
    if len(peak_indices) < 3:
        peak_indices = find_peaks(
            frequencies_sorted, amplitudes_sorted, threshold_ratio=0.02
        )

    # 如果还是少于3个，使用最简单的方法找峰值
    if len(peak_indices) < 3:
        # 按幅度排序，取前几个最大值作为峰值
        sorted_by_amplitude = np.argsort(amplitudes_sorted)[::-1]
        peak_indices = sorted_by_amplitude[
            : max(3, min(5, len(amplitudes_sorted) // 10))
        ]

    valley_indices = find_valleys(
        frequencies_sorted, amplitudes_sorted, threshold_ratio=0.3
    )  # 标注波峰点坐标，确保至少标注3个
    num_peaks_to_show = max(3, min(5, len(peak_indices)))
    for i, idx in enumerate(peak_indices[:num_peaks_to_show]):
        freq_val = frequencies_sorted[idx]
        amp_val = amplitudes_sorted[idx]

        ax.plot(
            freq_val,
            amp_val,
            "o",
            color="red",
            markersize=8,
            markeredgecolor="black",
            markeredgewidth=1,
        )
        # 简化标注，只显示坐标
        ax.annotate(
            f"({amp_val:.3f}, {freq_val:.2f})",
            xy=(freq_val, amp_val),
            xytext=(10, 10 + i * 15),
            textcoords="offset points",
            fontsize=10,
            color="black",
            fontweight="bold",
        )

    # 创建鼠标悬停标注
    annot = ax.annotate(
        "",
        xy=(0, 0),
        xytext=(20, 20),
        textcoords="offset points",
        bbox=dict(boxstyle="round", fc="yellow", alpha=0.8),
        arrowprops=dict(arrowstyle="->", connectionstyle="arc3,rad=0"),
    )
    annot.set_visible(False)

    def on_hover(event):
        """鼠标悬停事件处理"""
        if event.inaxes == ax:
            # 检查鼠标是否在数据点附近
            if event.xdata is not None and event.ydata is not None:
                # 找到最近的数据点
                distances = np.sqrt(
                    (
                        (frequencies_sorted - event.xdata)
                        / (np.max(frequencies_sorted) - np.min(frequencies_sorted))
                    )
                    ** 2
                    + (
                        (amplitudes_sorted - event.ydata)
                        / (np.max(amplitudes_sorted) - np.min(amplitudes_sorted))
                    )
                    ** 2
                )
                closest_idx = np.argmin(distances)

                # 放宽阈值，使鼠标更容易触发显示
                threshold = 0.05  # 5%的范围内认为是接近

                if distances[closest_idx] < threshold:
                    freq_val = frequencies_sorted[closest_idx]
                    amp_val = amplitudes_sorted[closest_idx]

                    annot.xy = (freq_val, amp_val)
                    annot.set_text(f"频率: {freq_val:.2f}\n幅度: {amp_val:.4f}")
                    annot.set_visible(True)
                else:
                    annot.set_visible(False)
            else:
                annot.set_visible(False)
        else:
            annot.set_visible(False)

        fig.canvas.draw_idle()

    # 连接鼠标移动事件
    fig.canvas.mpl_connect("motion_notify_event", on_hover)  # 设置图形属性
    ax.set_xlabel("频率", fontsize=14, fontweight="bold")
    ax.set_ylabel("幅度", fontsize=14, fontweight="bold")
    ax.set_title("幅度-频率特性曲线\n(标注波峰坐标)", fontsize=16, fontweight="bold")
    ax.grid(True, alpha=0.3, linestyle="--")
    ax.legend(loc="best", fontsize=10)

    plt.tight_layout()

    # 显示使用说明
    print(f"\n=== 使用说明 ===")
    print("将鼠标移动到数据点附近可以查看该点的详细坐标信息")

    # 打印波峰信息，确保显示至少3个
    print(f"\n=== 波峰坐标信息 ===")
    print(f"找到 {len(peak_indices)} 个峰值，显示前 {num_peaks_to_show} 个:")
    for i, idx in enumerate(peak_indices[:num_peaks_to_show]):
        freq_val = frequencies_sorted[idx]
        amp_val = amplitudes_sorted[idx]
        print(f"波峰{i+1}: (幅度={amp_val:.3f}, 频率={freq_val:.2f})")

    plt.show()

    return frequencies_sorted, amplitudes_sorted


if __name__ == "__main__":
    print("=== 开始绘制幅度-频率特性曲线 ===")
    result = plot_amplitude_frequency_curve()
