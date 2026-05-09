#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    FILE *fp;
    char buffer[1024];
    float volume_float = -1.0f;
    int is_muted = 0;

    // 使用 wpctl 获取默认音频接收器的信息
    fp = popen("wpctl get-volume @DEFAULT_AUDIO_SINK@", "r");

    if (fp == NULL) {
        fprintf(stderr, "Error: Failed to execute wpctl.\n");
        return 1;
    }

    // 读取输出
    // wpctl 的典型输出: "Volume: 0.65" 或 "Volume: 0.00 [MUTED]" (取决于版本)
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        // 1. 检查是否包含 "MUTED" 关键字
        if (strstr(buffer, "MUTED") != NULL) {
            is_muted = 1;
        }

        // 2. 解析音量数值
        // 查找 "Volume: " 字符串
        char *vol_ptr = strstr(buffer, "Volume:");
        if (vol_ptr != NULL) {
            // 跳过 "Volume: " (8个字符)
            vol_ptr += 8;
            
            // 读取浮点数 (例如 0.55)
            if (sscanf(vol_ptr, "%f", &volume_float) == 1) {
                break; 
            }
        }
    }

    pclose(fp);

    // --- 输出结果 ---

    if (is_muted) {
        // 🔇 静音图标 (Nerd Font 兼容)
        printf("\uf026\n");
    } else {
        if (volume_float >= 0.0f) {
            // 将 0.0-1.0 的小数转换为 0-100 的整数
            int volume_percent = (int)(volume_float * 100 + 0.5f); // +0.5 用于四舍五入
            
            // 限制最大值不超过 100 (防止浮点误差导致 101)
            if (volume_percent > 100) volume_percent = 100;

            printf("\uf028 %d%%\n", volume_percent);
        } else {
            fprintf(stderr, "Error parsing volume\n");
            return 1;
        }
    }

    return 0;
}

