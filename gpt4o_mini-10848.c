//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10
#define STARTX 1
#define STARTY 1

typedef struct {
    int x, y;
} Position;

void draw_board();
void draw_pacman(Position pacman);
void draw_ghost(Position ghost);
void draw_food(Position food);
void update_position(Position *pacman, char input);
int check_collision(Position pacman, Position food);

int main() {
    Position pacman = {2, 2};
    Position ghost = {WIDTH - 2, HEIGHT - 2};
    Position food = {WIDTH / 2, HEIGHT / 2};
    char input;

    initscr();
    noecho();
    cbreak();
    keypad(stdscr, TRUE);
    timeout(100); // Set a timeout for getch to be non-blocking

    while (1) {
        clear();
        draw_board();
        draw_pacman(pacman);
        draw_ghost(ghost);
        draw_food(food);
        refresh();

        input = getch();
        if (input == 'q') break; // Quit on 'q'

        update_position(&pacman, input);

        if (check_collision(pacman, food)) {
            food.x = rand() % (WIDTH - 2) + 1; // Respawn food randomly
            food.y = rand() % (HEIGHT - 2) + 1;
        }

        usleep(200000); // Sleep for 200ms
    }

    endwin();
    return 0;
}

void draw_board() {
    for (int x = 0; x < WIDTH; x++) {
        mvprintw(0, x, "#");
        mvprintw(HEIGHT, x, "#");
    }
    for (int y = 0; y <= HEIGHT; y++) {
        mvprintw(y, 0, "#");
        mvprintw(y, WIDTH, "#");
    }
}

void draw_pacman(Position pacman) {
    mvprintw(pacman.y, pacman.x, "C"); // Draw Pac-Man as 'C'
}

void draw_ghost(Position ghost) {
    mvprintw(ghost.y, ghost.x, "G"); // Draw Ghost as 'G'
}

void draw_food(Position food) {
    mvprintw(food.y, food.x, "."); // Draw Food as '.'
}

void update_position(Position *pacman, char input) {
    switch (input) {
        case KEY_UP:
            if (pacman->y > 1) pacman->y--;
            break;
        case KEY_DOWN:
            if (pacman->y < HEIGHT - 1) pacman->y++;
            break;
        case KEY_LEFT:
            if (pacman->x > 1) pacman->x--;
            break;
        case KEY_RIGHT:
            if (pacman->x < WIDTH - 1) pacman->x++;
            break;
    }
}

int check_collision(Position pacman, Position food) {
    return (pacman.x == food.x && pacman.y == food.y);
}