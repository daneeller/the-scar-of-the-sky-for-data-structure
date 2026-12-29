#include "search.h"
#include <stdio.h>

/* 查找与集合。在此实现接口，可添加 static 辅助函数。返回 int 的接口用 -2 表示尚未完成。 */

/* 12 公山梦的游戏 */
void get_hint(const char *secret, const char *guess, char result[]) {
    int bulls = 0;
    int cows = 0;
    int s_cnt[10] = {0};
    int g_cnt[10] = {0};

    for (int i = 0; secret[i] != '\0' && guess[i] != '\0'; ++i) {
        if (secret[i] == guess[i]) {
            bulls++;
        } else {
            s_cnt[secret[i] - '0']++;
            g_cnt[guess[i] - '0']++;
        }
    }

    for (int d = 0; d < 10; ++d) {
        cows += (s_cnt[d] < g_cnt[d]) ? s_cnt[d] : g_cnt[d];
    }

    snprintf(result, HINT_CAP, "%dA%dB", bulls, cows);
}
