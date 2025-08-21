//LLAMA2-13B DATASET v1.0 Category: Terminal Based Game ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

struct point {
    int x;
    int y;
};

struct grid {
    struct point *grid;
    int rows;
    int cols;
};

void init_grid(struct grid *g) {
    g->grid = malloc(WIDTH * HEIGHT * sizeof(struct point));
    g->rows = HEIGHT;
    g->cols = WIDTH;
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            g->grid[i * WIDTH + j].x = j;
            g->grid[i * WIDTH + j].y = i;
        }
    }
}

void print_grid(struct grid *g) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", g->grid[i * WIDTH + j].x);
        }
        printf("\n");
    }
}

void move_up(struct grid *g) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (g->grid[i * WIDTH + j].y > 0) {
                g->grid[i * WIDTH + j].y--;
            }
        }
    }
}

void move_down(struct grid *g) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (g->grid[i * WIDTH + j].y < HEIGHT - 1) {
                g->grid[i * WIDTH + j].y++;
            }
        }
    }
}

void move_left(struct grid *g) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (g->grid[i * WIDTH + j].x > 0) {
                g->grid[i * WIDTH + j].x--;
            }
        }
    }
}

void move_right(struct grid *g) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (g->grid[i * WIDTH + j].x < WIDTH - 1) {
                g->grid[i * WIDTH + j].x++;
            }
        }
    }
}

void game_loop(struct grid *g) {
    int move = 0;
    printf("Welcome to the Grateful Grid Game!\n");
    while (1) {
        move = getchar();
        switch (move) {
            case 'U':
                move_up(g);
                break;
            case 'D':
                move_down(g);
                break;
            case 'L':
                move_left(g);
                break;
            case 'R':
                move_right(g);
                break;
            case 'Q':
                return 0;
                break;
            default:
                printf("Invalid move. Please enter a valid key.\n");
                continue;
        }
        print_grid(g);
    }
}

int main() {
    struct grid g;
    init_grid(&g);
    game_loop(&g);
    return 0;
}