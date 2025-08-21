//Falcon2-11B DATASET v1.0 Category: Terminal Based Game ; Style: introspective
#include <stdio.h>
#include <curses.h>
#include <stdlib.h>
#include <time.h>

int main(int argc, char *argv[]) {
    initscr();
    start_color();
    init_pair(1, COLOR_WHITE, COLOR_BLACK);
    init_pair(2, COLOR_RED, COLOR_BLACK);
    init_pair(3, COLOR_GREEN, COLOR_BLACK);
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    timeout(-1);
    refresh();

    int width = 40;
    int height = 20;

    char *ball_colors[] = {"white", "red", "green"};
    int ball_colors_length = sizeof(ball_colors) / sizeof(char*);

    int ball_x = 0;
    int ball_y = 0;
    int score = 0;

    int moving_left = 0;
    int moving_right = 0;
    int moving_up = 0;
    int moving_down = 0;

    while (1) {
        wclear(stdscr);
        int ball_color_index = rand() % ball_colors_length;
        int ball_color = ball_colors[ball_color_index];
        attron(COLOR_PAIR(ball_color));
        move(ball_x, ball_y);
        wrefresh(stdscr);

        int key = getch();

        switch (key) {
            case 'w':
                moving_up = 1;
                break;
            case's':
                moving_down = 1;
                break;
            case 'a':
                moving_left = 1;
                break;
            case 'd':
                moving_right = 1;
                break;
        }

        if (moving_up == 1 && ball_y > 0) {
            ball_y--;
        }
        if (moving_down == 1 && ball_y < height - 1) {
            ball_y++;
        }
        if (moving_left == 1 && ball_x > 0) {
            ball_x--;
        }
        if (moving_right == 1 && ball_x < width - 1) {
            ball_x++;
        }

        if (ball_y == score && ball_x == 0) {
            wclear(stdscr);
            refresh();
            printf("Game Over!\n");
            printf("Your score was %d.\n", score);
            printf("Press any key to exit...\n");
            refresh();
            getch();
            endwin();
            exit(0);
        }

        if (ball_x == 0 || ball_x == width - 1 || ball_y == 0 || ball_y == height - 1) {
            ball_x = rand() % width;
            ball_y = rand() % height;
        }

        if (ball_y == score) {
            score++;
            wclear(stdscr);
            refresh();
            printf("New high score!\n");
            printf("Your new score is %d.\n", score);
            printf("Press any key to continue...\n");
            refresh();
            getch();
        }

        wrefresh(stdscr);
    }
}