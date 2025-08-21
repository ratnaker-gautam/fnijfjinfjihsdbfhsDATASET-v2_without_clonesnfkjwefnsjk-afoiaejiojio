//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define CELL_SIZE 20
#define FIELD_SIZE (WIDTH * HEIGHT)

typedef struct {
    int x;
    int y;
} Cell;

typedef struct {
    Cell cells[FIELD_SIZE];
} Field;

void initField(Field *field) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            field->cells[i * HEIGHT + j].x = i * CELL_SIZE;
            field->cells[i * HEIGHT + j].y = j * CELL_SIZE;
        }
    }
}

void drawField(Field *field) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            printf("{%d, %d} ", field->cells[i * HEIGHT + j].x, field->cells[i * HEIGHT + j].y);
        }
        printf("\n");
    }
}

void updateField(Field *field) {
    int i, j, next;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            next = (field->cells[i * HEIGHT + j].x + field->cells[i * HEIGHT + j].y) % 2;
            if (next == 0) {
                field->cells[i * HEIGHT + j].x++;
            } else {
                field->cells[i * HEIGHT + j].y++;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    Field field;
    initField(&field);
    drawField(&field);
    updateField(&field);
    drawField(&field);
    return 0;
}