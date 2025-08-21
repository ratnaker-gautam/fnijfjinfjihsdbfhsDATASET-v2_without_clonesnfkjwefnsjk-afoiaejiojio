//MISTRAL-7B DATASET v1.0 Category: Game of Life ; Style: protected
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

#define WIDTH 31
#define HEIGHT 21

typedef struct {
    int m_data[WIDTH][HEIGHT];
    int m_width;
    int m_height;
} game_of_life_t;

void game_of_life_init(game_of_life_t* self) {
    self->m_width = WIDTH;
    self->m_height = HEIGHT;
    for (int i = 0; i < self->m_height; ++i) {
        for (int j = 0; j < self->m_width; ++j) {
            self->m_data[j][i] = rand() % 2;
        }
    }
}

bool live_neighbours_count(int x, int y, const game_of_life_t* self) {
    int count = 0;
    for (int i = -1; i <= 1; ++i) {
        for (int j = -1; j <= 1; ++j) {
            if (i == 0 && j == 0) continue;
            int new_x = x + i;
            int new_y = y + j;
            if (new_x < 0 || new_x >= self->m_width || new_y < 0 || new_y >= self->m_height) continue;
            count += self->m_data[new_x][new_y];
        }
    }
    return count;
}

void game_of_life_update(game_of_life_t* self) {
    bool new_state[WIDTH][HEIGHT];
    for (int i = 0; i < self->m_height; ++i) {
        for (int j = 0; j < self->m_width; ++j) {
            new_state[j][i] = live_neighbours_count(j, i, self) == 2 ||
                              live_neighbours_count(j, i, self) == 3 ||
                              self->m_data[j][i] == 1;
        }
    }
    for (int i = 0; i < self->m_height; ++i) {
        for (int j = 0; j < self->m_width; ++j) {
            self->m_data[j][i] = new_state[j][i];
        }
    }
}

void print_grid(const game_of_life_t* self) {
    for (int i = 0; i < self->m_height; ++i) {
        for (int j = 0; j < self->m_width; ++j) {
            printf("%d", self->m_data[j][i]);
        }
        printf("\n");
    }
}

int main() {
    game_of_life_t game_of_life;
    game_of_life_init(&game_of_life);

    for (size_t generation = 0; generation < 10; ++generation) {
        printf("\nGeneration %zu:\n", generation);
        print_grid(&game_of_life);
        game_of_life_update(&game_of_life);
    }

    return EXIT_SUCCESS;
}