//MISTRAL-7B DATASET v1.0 Category: Table Game ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x, y;
} point;

typedef struct {
    int value;
    point location;
} element;

typedef struct {
    element table[10][10];
    int size_x, size_y;
} board;

void print_board(board b) {
    int i, j;
    for (i = 0; i < b.size_x; i++) {
        for (j = 0; j < b.size_y; j++) {
            printf(" %d ", b.table[i][j].value);
        }
        printf("\n");
    }
}

void generate_random_element(board *b) {
    point p = {rand() % b->size_x, rand() % b->size_y};
    element e = {rand() % 100 + 1, p};
    int i, j;

    for (i = 0; i < b->size_x; i++) {
        for (j = 0; j < b->size_y; j++) {
            if (b->table[i][j].location.x == p.x && b->table[i][j].location.y == p.y) {
                b->table[i][j] = e;
                return;
            }
        }
    }

    for (i = 0; i < b->size_x; i++) {
        for (j = 0; j < b->size_y; j++) {
            if (!b->table[i][j].value) {
                b->table[i][j] = e;
                return;
            }
        }
    }

    generate_random_element(b);
}

int main() {
    srand(time(NULL));

    board b = {.size_x = 10, .size_y = 10};

    printf("Table before generation:\n");
    print_board(b);

    generate_random_element(&b);

    printf("Table after generation:\n");
    print_board(b);

    return 0;
}