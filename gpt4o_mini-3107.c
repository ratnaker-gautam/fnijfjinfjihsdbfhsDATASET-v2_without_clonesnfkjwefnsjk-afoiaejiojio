//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <ncurses.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define FOOD_COUNT 10

typedef struct {
    int x, y;
} Position;

char grid[HEIGHT][WIDTH];
Position pacman;
Position food[FOOD_COUNT];
int score = 0;
int game_over = 0;

void initialize_grid() {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            grid[i][j] = ' ';
        }
    }
}

void place_food() {
    for (int i = 0; i < FOOD_COUNT; ++i) {
        food[i].x = rand() % (WIDTH - 2) + 1;  // Avoid walls
        food[i].y = rand() % (HEIGHT - 2) + 1; // Avoid walls
        grid[food[i].y][food[i].x] = '*';
    }
}

void draw_grid() {
    clear();
    for (int i = 0; i < WIDTH + 2; ++i)
        mvprintw(0, i, "#");
    for (int i = 1; i <= HEIGHT; ++i) {
        mvprintw(i, 0, "#");
        for (int j = 1; j <= WIDTH; ++j) {
            if (i - 1 == pacman.y && j - 1 == pacman.x) {
                mvprintw(i, j, "P");
            } else {
                mvprintw(i, j, "%c", grid[i - 1][j - 1]);
            }
        }
        mvprintw(i, WIDTH + 1, "#");
    }
    for (int i = 0; i < WIDTH + 2; ++i)
        mvprintw(HEIGHT + 1, i, "#");

    mvprintw(HEIGHT + 3, 0, "Score: %d", score);
    refresh();
}

void move_pacman(int dx, int dy) {
    int new_x = pacman.x + dx;
    int new_y = pacman.y + dy;

    if (new_x >= 0 && new_x < WIDTH && new_y >= 0 && new_y < HEIGHT) { 
        if (grid[new_y][new_x] == '*') {
            score++;
            grid[new_y][new_x] = ' ';
        }
        pacman.x = new_x;
        pacman.y = new_y;
    }
}

int main() {
    srand(time(NULL));
    pacman.x = WIDTH / 2;
    pacman.y = HEIGHT / 2;

    initialize_grid();
    place_food();

    initscr();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(FALSE);
    timeout(100);

    while (!game_over) {
        draw_grid();

        int ch = getch();
        switch (ch) {
            case KEY_UP:
                move_pacman(0, -1);
                break;
            case KEY_DOWN:
                move_pacman(0, 1);
                break;
            case KEY_LEFT:
                move_pacman(-1, 0);
                break;
            case KEY_RIGHT:
                move_pacman(1, 0);
                break;
            case 'q':
                game_over = 1;
                break;
            default:
                break;
        }
    }

    endwin();
    printf("Game Over! Your Score: %d\n", score);
    return 0;
}