#ifndef MAIN_H
#define MAIN_H


#define ROWS 25
#define COLS 50
#define MAX_HISTORY 200

typedef struct {
    int cells[ROWS][COLS];
    int generation;
} Grid;

typedef struct {
    int alive;
    int born;
    int died;
} Stats;


#endif
