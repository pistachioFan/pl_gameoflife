#include "history.h"

void history_init(History *h) {
    h->count = 0;
    h->current = -1;
}

void history_push(History *h, const Grid *g, const Stats *st) {
    // Если мы откатились назад и сделали новый шаг, отрезаем "будущее"
    if (h->current < h->count - 1) {
        h->count = h->current + 1;
    }

    // Если буфер переполнен, сдвигаем историю влево
    if (h->count >= MAX_HISTORY) {
        memmove(&h->states[0], &h->states[1], sizeof(Grid) * (MAX_HISTORY - 1));
        memmove(&h->stats[0], &h->stats[1], sizeof(Stats) * (MAX_HISTORY - 1));
        h->count = MAX_HISTORY - 1;
    }

    h->states[h->count] = *g;
    h->stats[h->count] = *st;
    h->current = h->count;
    h->count++;
}

int history_find_cycle(const History *h) {
    if (h->current <= 0) return 0;
    const Grid *curr = &h->states[h->current];

    for (int i = h->current - 1; i >= 0; i--) {
        if (memcmp(curr->cells, h->states[i].cells, sizeof(curr->cells)) == 0) {
            return h->current - i; // Возвращаем длину периода цикла
        }
    }
    return 0;
}

bool history_rollback(History *h, int steps) {
    if (h->current - steps < 0) return false;
    h->current -= steps;
    return true;
}
