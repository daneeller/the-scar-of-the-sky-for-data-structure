#include "intel.h"

/* 15 斥候密报
   桶内用 Keyword.next 连接不同的词，每个词用 reports 指向自己的编号链。
   试着依次插入 (神农鼎, 1)、(船舶, 6)、(神农鼎, 2)、(神农鼎, 1)。
   只写下面三个函数。结点创建、初始化和释放见 intel.h。 */

unsigned hash(const char *key) {
    unsigned h = 0;
    for (const unsigned char *p = (const unsigned char *)key; *p != '\0'; ++p) {
        h = (31u * h + *p) % TABLE_SIZE;
    }
    return h;
}

int insert(HashTable *table, const char *key, int id) {
    unsigned bucket = hash(key);
    Keyword *k = table->buckets[bucket];
    while (k != NULL) {
        if (strcmp(k->key, key) == 0) {
            IntelNode *tail = NULL;
            for (IntelNode *r = k->reports; r != NULL; r = r->next) {
                if (r->id == id) {
                    return 0;
                }
                tail = r;
            }
            IntelNode *node = new_report(id);
            if (node == NULL) {
                return -1;
            }
            if (tail == NULL) {
                k->reports = node;
            } else {
                tail->next = node;
            }
            return 1;
        }
        k = k->next;
    }

    Keyword *nk = new_keyword(key);
    if (nk == NULL) {
        return -1;
    }
    IntelNode *node = new_report(id);
    if (node == NULL) {
        free(nk);
        return -1;
    }
    nk->reports = node;
    nk->next = table->buckets[bucket];
    table->buckets[bucket] = nk;
    return 1;
}

const IntelNode *search(const HashTable *table, const char *key) {
    unsigned bucket = hash(key);
    for (const Keyword *k = table->buckets[bucket]; k != NULL; k = k->next) {
        if (strcmp(k->key, key) == 0) {
            return k->reports;
        }
    }
    return NULL;
}
