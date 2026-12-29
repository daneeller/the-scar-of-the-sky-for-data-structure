#include "stack.h"
#include <stddef.h>

/* 栈与递归。在此实现接口，可添加 static 辅助函数。-2 表示尚未完成。 */

/* 06 客栈十二级。用递归求解。 */
int stair_ways(int n) {
    if (n <= 1) {
        return 1;
    }
    return stair_ways(n - 1) + stair_ways(n - 2);
}

/* 07 山路四十级。另写一个非递归版本，保留上面的解法。 */
int stair_ways_fast(int n) {
    if (n <= 1) {
        return 1;
    }
    int prev2 = 1;
    int prev1 = 1;
    for (int i = 2; i <= n; ++i) {
        int current = prev1 + prev2;
        prev2 = prev1;
        prev1 = current;
    }
    return prev1;
}

/* 11 未了的心愿。先完成当前任务，再接取一组新嘱托。 */
int update_tasks(TaskStack *s, int done, const int next[], int n) {
    if (s == NULL || s->size < 0 || s->size > TASK_CAP) {
        return -1;
    }
    if (n < 0 || n > TASK_CAP || (n > 0 && next == NULL)) {
        return -1;
    }
    if (done < 0 || done > TASK_MAX_ID) {
        return -1;
    }
    if (done != 0 && (s->size == 0 || s->data[s->size - 1] != done)) {
        return -1;
    }

    int new_size = s->size - (done != 0 ? 1 : 0) + n;
    if (new_size > TASK_CAP) {
        return -1;
    }

    unsigned char seen[TASK_MAX_ID + 1] = {0};
    for (int i = 0; i < s->size; ++i) {
        int id = s->data[i];
        if (id < 1 || id > TASK_MAX_ID || seen[id]) {
            return -1;
        }
        seen[id] = 1;
    }
    for (int i = 0; i < n; ++i) {
        int id = next[i];
        if (id < 1 || id > TASK_MAX_ID || seen[id]) {
            return -1;
        }
        seen[id] = 1;
    }

    if (done != 0) {
        s->size--;
    }
    for (int i = n - 1; i >= 0; --i) {
        s->data[s->size++] = next[i];
    }

    return (s->size > 0) ? s->data[s->size - 1] : 0;
}
