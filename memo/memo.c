#include "memo.h"

/* 16 往事如烟。接口、结构体和边界条件见 memo.h。 */
int memo_append(Memo *book, Dialogue line) {
    if (book == NULL || book->size >= MEMO_CAP || line.speaker < 0 || line.speaker >= MEMO_ROLES) {
        return 0;
    }

    MemoNode *node = (MemoNode *)malloc(sizeof(MemoNode));
    if (node == NULL) {
        return 0;
    }

    int id = book->size;
    book->lines[id] = line;
    node->id = id;
    node->next = book->head[line.speaker];
    book->head[line.speaker] = node;
    book->size++;
    return 1;
}

int memo_contains(const char *text, const char *word) {
    if (word[0] == '\0') {
        return 1;
    }
    for (size_t i = 0; text[i] != '\0'; ++i) {
        size_t j = 0;
        while (word[j] != '\0' && text[i + j] == word[j]) {
            ++j;
        }
        if (word[j] == '\0') {
            return 1;
        }
    }
    return 0;
}

int memo_find(const Memo *book, int speaker, int chapter, const char *word, int out[]) {
    int count = 0;
    if (speaker == -1) {
        for (int i = book->size - 1; i >= 0; --i) {
            if ((chapter == 0 || book->lines[i].chapter == chapter)
                && memo_contains(book->lines[i].text, word)) {
                out[count++] = i;
            }
        }
    } else if (speaker >= 0 && speaker < MEMO_ROLES) {
        for (const MemoNode *p = book->head[speaker]; p != NULL; p = p->next) {
            int i = p->id;
            if ((chapter == 0 || book->lines[i].chapter == chapter)
                && memo_contains(book->lines[i].text, word)) {
                out[count++] = i;
            }
        }
    }
    return count;
}

void memo_context(const Memo *book, int id, int range[2]) {
    int chap = book->lines[id].chapter;
    int sc = book->lines[id].scene;
    int lo = id;
    int hi = id;

    while (lo > 0 && id - lo < 2
           && book->lines[lo - 1].chapter == chap
           && book->lines[lo - 1].scene == sc) {
        --lo;
    }
    while (hi + 1 < book->size && hi - id < 2
           && book->lines[hi + 1].chapter == chap
           && book->lines[hi + 1].scene == sc) {
        ++hi;
    }

    range[0] = lo;
    range[1] = hi;
}

void memo_clear(Memo *book) {
    if (book == NULL) {
        return;
    }
    for (int r = 0; r < MEMO_ROLES; ++r) {
        MemoNode *p = book->head[r];
        while (p != NULL) {
            MemoNode *next = p->next;
            free(p);
            p = next;
        }
        book->head[r] = NULL;
    }
    book->size = 0;
}
