#ifndef PATTERNS_H
#define PATTERNS_H

#include "main.h"
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

void load_preset_glider(Grid *g);
void load_preset_pulsar(Grid *g);
void load_preset_gun(Grid *g);
bool load_pattern_file(Grid *g, const char *filename);

#endif