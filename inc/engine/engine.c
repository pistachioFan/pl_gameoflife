#include "engine/engine.h"

void init_rule_b3s23(RuleTable *rule) {
    memset(rule, 0, sizeof(RuleTable));
    rule->birth[3] = 1;   // B3
    rule->survive[2] = 1; // S2
    rule->survive[3] = 1; // S3
}

int count_neighbors(const Grid *g, int r, int c) {
    int count = 0;
    for (int dr = -1; dr <= 1; dr++) {
        for (int dc = -1; dc <= 1; dc++) {
            if (dr == 0 && dc == 0) continue;
            int nr = (r + dr + ROWS) % ROWS;
            int nc = (c + dc + COLS) % COLS;
            count += g->cells[nr][nc];
        }
    }
    return count;
}

void calc_initial_stats(const Grid *g, Stats *st) {
    st->alive = 0;
    st->born = 0;
    st->died = 0;
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            if (g->cells[r][c]) st->alive++;
        }
    }
}

void step_generation(const Grid *curr, Grid *next, const RuleTable *rule, Stats *st) {
    st->alive = 0;
    st->born = 0;
    st->died = 0;
    next->generation = curr->generation + 1;

    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            int n = count_neighbors(curr, r, c);
            int is_alive = curr->cells[r][c];
            int next_state = 0;

            if (is_alive) {
                next_state = rule->survive[n];
                if (!next_state) st->died++;
            } else {
                next_state = rule->birth[n];
                if (next_state) st->born++;
            }

            next->cells[r][c] = next_state;
            if (next_state) st->alive++;
        }
    }
}
