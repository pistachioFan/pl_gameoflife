#include "main.h"
#include "engine/engine.h"
#include "patterns/patterns.h"
#include "history/history.h"
#include "ui/ui.h"
#include <locale.h>



int main(void) {
    setlocale(LC_ALL, ""); // Для корректного вывода кириллицы в ncurses

    RuleTable rule;
    History hist;
    Grid current_grid;
    Stats current_stats;
    char status_msg[128] = "Загружен стартовый пресет: Планер";

    init_rule_b3s23(&rule);
    history_init(&hist);

    load_pattern_file(&current_grid, "pattern.txt"); // знаю, не стоит так менять что то в коде
    calc_initial_stats(&current_grid, &current_stats);
    history_push(&hist, &current_grid, &current_stats);

    ui_init();

    bool running = true;
    while (running) {
        int cycle = history_find_cycle(&hist);
        ui_draw(&hist.states[hist.current], &hist.stats[hist.current], cycle, status_msg);
        status_msg[0] = '\0';

        int ch = getch();
        switch (ch) {
            case 'n':
            case 'N':
            case KEY_RIGHT: {
                if (hist.current < hist.count - 1) {
                    // Листаем вперед по уже вычисленной истории
                    hist.current++;
                } else {
                    // Вычисляем новое поколение
                    Grid next_grid;
                    Stats next_stats;
                    step_generation(&hist.states[hist.current], &next_grid, &rule, &next_stats);
                    history_push(&hist, &next_grid, &next_stats);
                }
                break;
            }
            case 'b':
            case 'B':
            case KEY_LEFT: {
                if (!history_rollback(&hist, 1)) {
                    snprintf(status_msg, sizeof(status_msg), "Вы в самом начале истории (поколение 0).");
                }
                break;
            }
            case 'r':
            case 'R': {
                if (history_rollback(&hist, 5)) {
                    snprintf(status_msg, sizeof(status_msg), "Откат на 5 шагов назад выполнен.");
                } else {
                    snprintf(status_msg, sizeof(status_msg), "Недостаточно шагов для отката на 5 поколений.");
                }
                break;
            }
            case '1':
                load_preset_glider(&current_grid);
                calc_initial_stats(&current_grid, &current_stats);
                history_init(&hist);
                history_push(&hist, &current_grid, &current_stats);
                snprintf(status_msg, sizeof(status_msg), "Загружен Планер.");
                break;
            case '2':
                load_preset_pulsar(&current_grid);
                calc_initial_stats(&current_grid, &current_stats);
                history_init(&hist);
                history_push(&hist, &current_grid, &current_stats);
                snprintf(status_msg, sizeof(status_msg), "Загружен Пульсар.");
                break;
            case '3':
                load_preset_gun(&current_grid);
                calc_initial_stats(&current_grid, &current_stats);
                history_init(&hist);
                history_push(&hist, &current_grid, &current_stats);
                snprintf(status_msg, sizeof(status_msg), "Загружено Планерное ружье.");
                break;
            case 'f':
            case 'F':
                if (load_pattern_file(&current_grid, "pattern.txt")) {
                    calc_initial_stats(&current_grid, &current_stats);
                    history_init(&hist);
                    history_push(&hist, &current_grid, &current_stats);
                    snprintf(status_msg, sizeof(status_msg), "Фигура загружена из pattern.txt.");
                } else {
                    snprintf(status_msg, sizeof(status_msg), "Ошибка: файл pattern.txt не найден!");
                }
                break;
            case 's':
            case 'S':
                if (save_snapshot(&hist.states[hist.current], &hist.stats[hist.current], "out.txt")) {
                    snprintf(status_msg, sizeof(status_msg), "Снимок сохранен в out.txt.");
                } else {
                    snprintf(status_msg, sizeof(status_msg), "Ошибка сохранения в out.txt!");
                }
                break;
            case 'q':
            case 'Q':
                running = false;
                break;
        }
    }

    ui_close(); 
    return 0;
}
