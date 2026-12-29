#include "graph.h"

/* 图。在此实现接口，可添加 static 辅助函数。-2 表示尚未完成。 */

/* 09 赶往祭场。每次出队时用 visit_junction(u) 记录路口，供游戏回放。 */
int shortest_path(const Cave *g, int start, int end, int path[JUNCTIONS]) {
    int queue[JUNCTIONS];
    int visited[JUNCTIONS] = {0};
    int parent[JUNCTIONS];
    for (int i = 0; i < g->n; ++i) {
        parent[i] = -1;
    }

    int front = 0, rear = 0;
    visited[start] = 1;
    queue[rear++] = start;

    while (front < rear) {
        int u = queue[front++];
        visit_junction(u);
        if (u == end) {
            break;
        }
        for (int i = 0; i < g->degree[u]; ++i) {
            int v = g->adj[u][i];
            if (!visited[v]) {
                visited[v] = 1;
                parent[v] = u;
                queue[rear++] = v;
            }
        }
    }

    if (!visited[end]) {
        return 0;
    }

    int rev[JUNCTIONS];
    int len = 0;
    for (int cur = end; cur != -1; cur = parent[cur]) {
        rev[len++] = cur;
    }
    for (int i = 0; i < len; ++i) {
        path[i] = rev[len - 1 - i];
    }
    return len;
}
