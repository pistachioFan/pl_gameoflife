#ifndef ENGINE_H
#define ENGINE_H
#include "main.h"

typedef struct {
    int birth[9];   // 1 если клетка рождается при i соседях
    int survive[9]; // 1 если клетка выживает при i соседях
} RuleTable;

void init_rule_b3s23(RuleTable *rule);
int count_neighbors(const Grid *g, int r, int c);
void step_generation(const Grid *curr, Grid *next, const RuleTable *rule, Stats *st);
void calc_initial_stats(const Grid *g, Stats *st);

#endif