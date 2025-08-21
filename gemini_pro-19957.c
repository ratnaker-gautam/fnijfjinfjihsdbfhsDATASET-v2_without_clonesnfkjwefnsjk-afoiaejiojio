//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

#define WIDTH  80
#define HEIGHT 25

typedef struct {
    uint8_t  count;
    bool     alive;
} cell_t;

static inline uint8_t get(cell_t *cells, int x, int y) {
    return cells[(y * WIDTH) + x].count;
}

static inline void set(cell_t *cells, int x, int y, uint8_t count) {
    cells[(y * WIDTH) + x].count = count;
}

static inline bool alive(cell_t *cells, int x, int y) {
    return cells[(y * WIDTH) + x].alive;
}

static inline void set_alive(cell_t *cells, int x, int y, bool alive) {
    cells[(y * WIDTH) + x].alive = alive;
}

static void update_cell(cell_t *cells, int x, int y) {
    uint8_t count = get(cells, x, y);

    set_alive(cells, x, y, (count == 3) || ((count == 2) && alive(cells, x, y)));
}

static void print_cells(cell_t *cells) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", alive(cells, x, y) ? '*' : '.');
        }
        printf("\n");
    }
}

static void update_generation(cell_t *cells) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            update_cell(cells, x, y);
        }
    }
}

static void init_cells(cell_t *cells) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            set(cells, x, y, 0);
            set_alive(cells, x, y, false);
        }
    }
}

int main(void) {
    cell_t cells[WIDTH * HEIGHT];

    init_cells(cells);

    set(cells, 25,  1, 1);
    set(cells, 25,  2, 1);
    set(cells, 25,  3, 1);
    set(cells, 24,  2, 1);
    set(cells, 26,  2, 1);

    print_cells(cells);

    for (int i = 0; i < 10; i++) {
        printf("\n\n");
        update_generation(cells);
        print_cells(cells);
    }

    return 0;
}