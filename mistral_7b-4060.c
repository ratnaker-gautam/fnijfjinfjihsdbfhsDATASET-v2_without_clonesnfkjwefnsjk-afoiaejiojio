//MISTRAL-7B DATASET v1.0 Category: Memory management ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define WIDTH 21
#define HEIGHT 11

typedef struct memory_cell {
    size_t size;
    int alive;
    struct memory_cell* next;
} memory_cell;

memory_cell* memory_map;

void print_memory_map() {
    int i, j;
    memory_cell* current = memory_map;

    for(i = 0; i < HEIGHT; i++) {
        for(j = 0; j < WIDTH; j++) {
            if(current != NULL) {
                printf(current->alive ? "X " : "  ");
                current = current->next;
            } else {
                printf("  ");
            }
        }
        printf("\n");
        current = memory_map;
    }
}

void allocate_random_block(size_t size) {
    memory_cell* new_cell = (memory_cell*) malloc(sizeof(memory_cell) + size);
    if(new_cell != NULL) {
        new_cell->size = size;
        new_cell->alive = rand() % 2;
        new_cell->next = memory_map;
        memory_map = new_cell;
    }
}

void check_neighbours(memory_cell* cell) {
    int alive_neighbours = 0;

    memory_cell* current = cell->next;
    while(current != NULL) {
        if(current - 1 > cell && current->alive) alive_neighbours++;
        if(current + 1 > cell && current->alive) alive_neighbours++;
        if(current->size > cell->size) alive_neighbours++;
        if(current->size < cell->size) alive_neighbours++;

        current = current->next;
    }

    current = cell->next;
    if(current != NULL && current < cell) {
        if(current->alive) alive_neighbours++;
    }

    current = cell->next;
    if(current != NULL && current < cell && current->size > cell->size) alive_neighbours++;

    if(alive_neighbours < 2 || alive_neighbours > 3) {
        free(cell);
    } else {
        cell->alive = 1;
    }
}

void update_memory_map() {
    memory_cell* current = memory_map;

    while(current != NULL) {
        check_neighbours(current);
        current = current->next;
    }
}

int main() {
    srand(time(NULL));

    memory_map = NULL;

    int i;
    for(i = 0; i < 20; i++) {
        allocate_random_block(RAND_MAX % (WIDTH * HEIGHT));
    }

    clock_t start = clock();

    for(i = 0; i < 100; i++) {
        update_memory_map();
    }

    print_memory_map();

    clock_t end = clock();
    printf("\nSimulation time: %lfms\n", (end - start) / (double) CLOCKS_PER_SEC * 1000);

    return 0;
}