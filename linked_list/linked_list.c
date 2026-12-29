#include "linked_list.h"
#include <stdlib.h>
#include <limits.h>

/* 链表。在此实现接口，可添加 static 辅助函数。-2 表示尚未完成。 */

/* 01 封面选章，建立双向循环链表 */
int init_cover(ChapterMenu *menu, const int order[], int n) {
    if (menu == NULL) {
        return -1;
    }
    if (n <= 0 || n > CHAPTERS || order == NULL) {
        menu->current = NULL;
        return -1;
    }

    for (int i = 0; i < n; ++i) {
        int id = order[i];
        int prev_id = order[(i + n - 1) % n];
        int next_id = order[(i + 1) % n];
        menu->nodes[id].id = id;
        menu->nodes[id].prev = &menu->nodes[prev_id];
        menu->nodes[id].next = &menu->nodes[next_id];
    }

    menu->current = &menu->nodes[order[0]];
    return order[0];
}

/* 01 封面选章，响应左右方向键 */
int move_cover(ChapterMenu *menu, RingOp direction) {
    if (menu == NULL || menu->current == NULL) {
        return -1;
    }
    menu->current = (direction == LEFT) ? menu->current->prev : menu->current->next;
    return menu->current->id;
}

/* 02 初得宝物。带头结点的单链表，先查找，再决定合并还是尾插。 */
int bag_add(BagNode *head, int itemId, int quantity) {
    if (head == NULL || itemId < 0 || quantity <= 0) {
        return 0;
    }

    BagNode *current = head;
    while (current->next != NULL) {
        current = current->next;
        if (current->itemId == itemId) {
            if (current->quantity > INT_MAX - quantity) {
                return 0;
            }
            current->quantity += quantity;
            return 1;
        }
    }

    BagNode *newNode = (BagNode *)malloc(sizeof(BagNode));
    if (newNode == NULL) {
        return 0;
    }

    newNode->itemId = itemId;
    newNode->quantity = quantity;
    newNode->next = NULL;

    current->next = newNode;
    return 1;
}

/* 03 行囊用药。消耗指定数量，用完时删除并释放结点。 */
int bag_consume(BagNode *head, int itemId, int quantity) {
    if (head == NULL || itemId < 0 || quantity <= 0) {
        return 0;
    }

    BagNode *prev = head;
    BagNode *current = head->next;
    while (current != NULL) {
        if (current->itemId == itemId) {
            if (current->quantity < quantity) {
                return 0;
            }
            current->quantity -= quantity;
            if (current->quantity == 0) {
                prev->next = current->next;
                free(current);
            }
            return 1;
        }
        prev = current;
        current = current->next;
    }

    return 0;
}

/* 10 保存游戏进度。复制人物状态和整条行囊链表，失败时保留原存档。 */
int save_game(SaveSlot *slot, const GameState *current) {
    /* TODO 在这里实现独立存档。 */
    return -2;
}

/* 14 并肩作战 */
int merge_cues(Cue pool[], int action, int sound) {
    return -2;
}
