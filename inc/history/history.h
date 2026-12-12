#ifndef HISTORY_H
#define HISTORY_H

#include <stdbool.h>
#include <string.h>
#include "main.h"

typedef struct {
    Grid states[MAX_HISTORY];
    Stats stats[MAX_HISTORY];
    int count;   //  всего поколений записано
    int current; // индекс текущего просматриваемого поколения
} History;

void history_init(History *h);
void history_push(History *h, const Grid *g, const Stats *st);
int history_find_cycle(const History *h);
bool history_rollback(History *h, int steps);

#endif
