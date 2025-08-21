//Code Llama-13B DATASET v1.0 Category: Maze Route Finder ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_MAZE_SIZE 100
#define MAX_PATH_SIZE 1000

struct maze_cell {
    char type;
    int x, y;
    struct maze_cell* prev;
};

struct maze {
    int width, height;
    struct maze_cell cells[MAX_MAZE_SIZE][MAX_MAZE_SIZE];
};

void init_maze(struct maze* m) {
    for (int i = 0; i < m->width; i++) {
        for (int j = 0; j < m->height; j++) {
            m->cells[i][j].type = ' ';
            m->cells[i][j].prev = NULL;
        }
    }
}

void print_maze(struct maze* m) {
    for (int i = 0; i < m->width; i++) {
        for (int j = 0; j < m->height; j++) {
            printf("%c ", m->cells[i][j].type);
        }
        printf("\n");
    }
}

void add_wall(struct maze* m, int x, int y) {
    m->cells[x][y].type = 'X';
}

void add_path(struct maze* m, int x, int y) {
    m->cells[x][y].type = ' ';
}

void add_start(struct maze* m, int x, int y) {
    m->cells[x][y].type = 'S';
}

void add_end(struct maze* m, int x, int y) {
    m->cells[x][y].type = 'E';
}

void find_path(struct maze* m) {
    struct maze_cell* current = &m->cells[0][0];
    struct maze_cell* next = NULL;
    while (current->type != 'E') {
        if (current->type == ' ') {
            next = &m->cells[current->x][current->y + 1];
            if (next->type != 'X') {
                next->type = ' ';
                next->prev = current;
            }
            next = &m->cells[current->x + 1][current->y];
            if (next->type != 'X') {
                next->type = ' ';
                next->prev = current;
            }
            next = &m->cells[current->x][current->y - 1];
            if (next->type != 'X') {
                next->type = ' ';
                next->prev = current;
            }
            next = &m->cells[current->x - 1][current->y];
            if (next->type != 'X') {
                next->type = ' ';
                next->prev = current;
            }
        }
        current = current->prev;
    }
}

int main() {
    struct maze m;
    m.width = 10;
    m.height = 10;
    init_maze(&m);
    add_wall(&m, 0, 0);
    add_wall(&m, 0, 1);
    add_wall(&m, 0, 2);
    add_wall(&m, 1, 0);
    add_wall(&m, 1, 1);
    add_wall(&m, 1, 2);
    add_wall(&m, 2, 0);
    add_wall(&m, 2, 1);
    add_wall(&m, 2, 2);
    add_start(&m, 0, 3);
    add_end(&m, 5, 3);
    find_path(&m);
    print_maze(&m);
    return 0;
}