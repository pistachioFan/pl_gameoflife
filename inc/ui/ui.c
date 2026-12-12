#include "ui/ui.h"


void ui_init(void) {
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);
}

void ui_close(void) {
    endwin();
}

void ui_draw(const Grid *g, const Stats *st, int cycle_len, const char *msg) {
    erase();

    // Рисуем рамку вокруг поля
    mvaddch(0, 0, '+');
    mvaddch(0, COLS + 1, '+');
    mvaddch(ROWS + 1, 0, '+');
    mvaddch(ROWS + 1, COLS + 1, '+');

    for (int c = 1; c <= COLS; c++) {
        mvaddch(0, c, '-');
        mvaddch(ROWS + 1, c, '-');
    }
    for (int r = 1; r <= ROWS; r++) {
        mvaddch(r, 0, '|');
        mvaddch(r, COLS + 1, '|');
    }

    // Отрисовка клеток
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            mvaddch(r + 1, c + 1, g->cells[r][c] ? '#' : ' ');
        }
    }

    // Статистика и меню
    int info_y = ROWS + 3;
    mvprintw(info_y, 0, "Поколение: %d | Живых: %d | Родилось: %d | Умерло: %d",
             g->generation, st->alive, st->born, st->died);

    if (cycle_len > 0) {
        mvprintw(info_y + 1, 0, "ВНИМАНИЕ: Обнаружен цикл (период: %d покол.)!", cycle_len);
    } else {
        mvprintw(info_y + 1, 0, "Статус: Эволюция продолжается");
    }

    mvprintw(info_y + 3, 0, "[N / Стрелка вправо] Шаг вперед   [B / Стрелка влево] Шаг назад   [R] Откат на 5 шагов");
    mvprintw(info_y + 4, 0, "[1] Планер   [2] Пульсар   [3] Пушка   [F] Из pattern.txt   [S] Сохранить в out.txt   [Q] Выход");

    if (msg && msg[0] != '\0') {
        mvprintw(info_y + 6, 0, "Сообщение: %s", msg);
    }

    refresh();
}

bool save_snapshot(const Grid *g, const Stats *st, const char *filename) {
    FILE *f = fopen(filename, "w");
    if (!f) return false;

    fprintf(f, "Поколение: %d | Живых: %d | Родилось: %d | Умерло: %d\n",
            g->generation, st->alive, st->born, st->died);
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            fputc(g->cells[r][c] ? 'O' : '.', f);
        }
        fputc('\n', f);
    }
    fclose(f);
    return true;
}
