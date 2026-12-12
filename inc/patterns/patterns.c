#include "patterns/patterns.h"

static void clear_grid(Grid *g) { 
    memset(g->cells, 0, sizeof(g->cells)); 
    g->generation = 0; 
} 
 
static void put_pattern(Grid *g, int start_r, int start_c, const char **rows, int h) { 
    clear_grid(g); 
    for (int r = 0; r < h && (start_r + r) < ROWS; r++) { 
        for (int c = 0; rows[r][c] != '\0' && (start_c + c) < COLS; c++) { 
            if (rows[r][c] == 'O' || rows[r][c] == '#' || rows[r][c] == '1') { 
                g->cells[start_r + r][start_c + c] = 1; 
            } 
        } 
    } 
} 
 
void load_preset_glider(Grid *g) { 
    const char *pat[] = { 
        ".O.", 
        "..O", 
        "OOO" 
    }; 
    put_pattern(g, 2, 2, pat, 3); 
} 
 
void load_preset_pulsar(Grid *g) { 
    const char *pat[] = { 
        "..OOO...OOO..", 
        ".............", 
        "O....O.O....O", 
        "O....O.O....O", 
        "O....O.O....O", 
        "..OOO...OOO..", 
        ".............", 
        "..OOO...OOO..", 
        "O....O.O....O", 
        "O....O.O....O", 
        "O....O.O....O", 
        ".............", 
        "..OOO...OOO.." 
    }; 
    put_pattern(g, 5, 18, pat, 13); 
} 
 
void load_preset_gun(Grid *g) { 
    const char *pat[] = { 
        "........................O...........", 
        "......................O.O...........", 
        "............OO......OO............OO", 
        "...........O...O....OO............OO", 
        "OO........O.....O...OO..............", 
        "OO........O...O.OO....O.O...........", 
        "..........O.....O.......O...........", 
        "...........O...O....................", 
        "............OO......................" 
    }; 
    put_pattern(g, 2, 2, pat, 9); 
} 
 
bool load_pattern_file(Grid *g, const char *filename) { 
    FILE *f = fopen(filename, "r"); 
    if (!f) return false; 
 
    clear_grid(g); 
    char line[256]; 
    int r = 2; // Небольшой отступ от края 
    while (fgets(line, sizeof(line), f) && r < ROWS - 1) { 
        for (int c = 0; line[c] != '\0' && (c + 2) < COLS - 1; c++) { 
            if (line[c] == 'O' || line[c] == '#' || line[c] == '1') { 
                g->cells[r][c + 2] = 1; 
            } 
        } 
        r++; 
    } 
    fclose(f); 
    return true; 
} 
