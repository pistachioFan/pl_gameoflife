#ifndef UI_H
#define UI_H
#include "main.h"

void ui_init(void);
void ui_close(void);
void ui_draw(const Grid *g, const Stats *st, int cycle_len, const char *msg);
bool save_snapshot(const Grid *g, const Stats *st, const char *filename);

#endif