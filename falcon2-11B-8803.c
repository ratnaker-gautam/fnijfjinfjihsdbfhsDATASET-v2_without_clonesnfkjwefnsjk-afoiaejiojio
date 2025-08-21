//Falcon2-11B DATASET v1.0 Category: Stock market tracker ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ncurses.h>

#define WINDOW_HEIGHT 5
#define WINDOW_WIDTH 20
#define PRICE_WIDTH 7
#define PERCENTAGE_WIDTH 7

int main(int argc, char **argv) {
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    start_color();
    init_pair(1, COLOR_WHITE, COLOR_BLACK);
    init_pair(2, COLOR_BLACK, COLOR_WHITE);

    int window = newwin(WINDOW_HEIGHT, WINDOW_WIDTH, 0, 0);
    wattron(window, A_BOLD);
    mvwprintw(window, 0, 0, "Stock Price Tracker");
    wattron(window, A_NORMAL);

    int price = 100;
    int percentage = 0;
    int changed = 0;

    int last_price = price;
    int last_percentage = percentage;

    while (1) {
        int px = WINDOW_WIDTH - PRICE_WIDTH - 1;
        int py = WINDOW_HEIGHT - 2;
        mvwprintw(window, py, px, "Price: ");
        mvwprintw(window, py, px + PRICE_WIDTH, "%3d", price);
        mvwprintw(window, py + 1, px, "Change: ");
        mvwprintw(window, py + 1, px + PRICE_WIDTH, "%3d%%", percentage);
        wrefresh(window);

        int c = wgetch(window);
        if (c == 'q') break;

        if (c == 'c') {
            price = rand() % 100 + 1;
            percentage = (price - last_price) * 100 / last_price;
        }

        if (price!= last_price || percentage!= last_percentage) {
            changed = 1;
            last_price = price;
            last_percentage = percentage;
        }
    }

    delwin(window);
    endwin();

    return 0;
}