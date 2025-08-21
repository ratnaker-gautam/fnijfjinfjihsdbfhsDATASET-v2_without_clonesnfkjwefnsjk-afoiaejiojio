//GEMINI-pro DATASET v1.0 Category: Pac-Man Game Clone ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 28
#define HEIGHT 31

enum { EMPTY, WALL, PACMAN, GHOST_RED, GHOST_PINK, GHOST_BLUE, GHOST_ORANGE };
enum { UP, DOWN, LEFT, RIGHT };

struct ghost {
    int x, y;
    int direction;
    int speed;
};

char level[HEIGHT][WIDTH] = {
    "#############################",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#############################"
};

int pacman_x, pacman_y;
int score;

int ghosts_count;
struct ghost ghosts[4];

int game_over;

void init_game() {
    pacman_x = 14;
    pacman_y = 15;
    score = 0;

    ghosts_count = 4;
    for (int i = 0; i < ghosts_count; i++) {
        ghosts[i].x = rand() % (WIDTH - 2) + 1;
        ghosts[i].y = rand() % (HEIGHT - 2) + 1;
        ghosts[i].direction = rand() % 4;
        ghosts[i].speed = 1;
    }

    game_over = 0;
}

void draw_level() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            switch (level[i][j]) {
                case WALL:
                    printf("#");
                    break;
                case PACMAN:
                    printf("O");
                    break;
                case GHOST_RED:
                    printf("R");
                    break;
                case GHOST_PINK:
                    printf("P");
                    break;
                case GHOST_BLUE:
                    printf("B");
                    break;
                case GHOST_ORANGE:
                    printf("O");
                    break;
                default:
                    printf(" ");
                    break;
            }
        }
        printf("\n");
    }
}

void move_pacman(int direction) {
    switch (direction) {
        case UP:
            if (level[pacman_y - 1][pacman_x] != WALL) {
                level[pacman_y][pacman_x] = EMPTY;
                pacman_y--;
                level[pacman_y][pacman_x] = PACMAN;
            }
            break;
        case DOWN:
            if (level[pacman_y + 1][pacman_x] != WALL) {
                level[pacman_y][pacman_x] = EMPTY;
                pacman_y++;
                level[pacman_y][pacman_x] = PACMAN;
            }
            break;
        case LEFT:
            if (level[pacman_y][pacman_x - 1] != WALL) {
                level[pacman_y][pacman_x] = EMPTY;
                pacman_x--;
                level[pacman_y][pacman_x] = PACMAN;
            }
            break;
        case RIGHT:
            if (level[pacman_y][pacman_x + 1] != WALL) {
                level[pacman_y][pacman_x] = EMPTY;
                pacman_x++;
                level[pacman_y][pacman_x] = PACMAN;
            }
            break;
    }
}

void move_ghosts() {
    for (int i = 0; i < ghosts_count; i++) {
        int dx = 0, dy = 0;
        switch (ghosts[i].direction) {
            case UP:
                dy = -1;
                break;
            case DOWN:
                dy = 1;
                break;
            case LEFT:
                dx = -1;
                break;
            case RIGHT:
                dx = 1;
                break;
        }

        if (level[ghosts[i].y + dy][ghosts[i].x + dx] != WALL) {
            level[ghosts[i].y][ghosts[i].x] = EMPTY;
            ghosts[i].x += dx;
            ghosts[i].y += dy;
            level[ghosts[i].y][ghosts[i].x] = GHOST_RED + i;
        } else {
            ghosts[i].direction = rand() % 4;
        }
    }
}

void check_collisions() {
    for (int i = 0; i < ghosts_count; i++) {
        if (ghosts[i].x == pacman_x && ghosts[i].y == pacman_y) {
            game_over = 1;
        }
    }
}

int main() {
    srand(time(NULL));
    init_game();

    while (!game_over) {
        draw_level();
        printf("Score: %d\n", score);

        char input;
        scanf(" %c", &input);

        switch (input) {
            case 'w':
                move_pacman(UP);
                break;
            case 's':
                move_pacman(DOWN);
                break;
            case 'a':
                move_pacman(LEFT);
                break;
            case 'd':
                move_pacman(RIGHT);
                break;
            case 'q':
                game_over = 1;
                break;
        }

        move_ghosts();
        check_collisions();
    }

    printf("Game over!\n");
    printf("Score: %d\n", score);

    return 0;
}