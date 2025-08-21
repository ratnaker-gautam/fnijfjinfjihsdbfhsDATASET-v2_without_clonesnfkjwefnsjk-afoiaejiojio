//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>

#define MAX_ROWS 5
#define MAX_COLS 10

typedef struct Alien {
    int row, col;
    char direction;
} Alien;

void initialize_aliens(Alien *aliens);
void move_aliens(Alien *aliens);
void draw_aliens(Alien *aliens);

int main() {
    Alien aliens[MAX_ROWS * MAX_COLS];
    initialize_aliens(aliens);
    move_aliens(aliens);
    draw_aliens(aliens);

    return 0;
}

void initialize_aliens(Alien *aliens) {
    for (int r = 0; r < MAX_ROWS; r++) {
        for (int c = 0; c < MAX_COLS; c++) {
            aliens[r * MAX_COLS + c].row = r;
            aliens[r * MAX_COLS + c].col = c;
            aliens[r * MAX_COLS + c].direction = 'r';
        }
    }
}

void move_aliens(Alien *aliens) {
    for (int i = 0; i < MAX_ROWS * MAX_COLS; i++) {
        switch (aliens[i].direction) {
            case 'r':
                aliens[i].col++;
                break;
            case 'l':
                aliens[i].col--;
                break;
            case 'u':
                aliens[i].row--;
                break;
            case 'd':
                aliens[i].row++;
                break;
        }

        if (aliens[i].col >= MAX_COLS - 1) {
            aliens[i].direction = 'u';
        } else if (aliens[i].col <= 0) {
            aliens[i].direction = 'd';
        }
    }
}

void draw_aliens(Alien *aliens) {
    for (int r = 0; r < MAX_ROWS; r++) {
        for (int c = 0; c < MAX_COLS; c++) {
            if (aliens[r * MAX_COLS + c].row >= 0 && aliens[r * MAX_COLS + c].row < MAX_ROWS && aliens[r * MAX_COLS + c].col >= 0 && aliens[r * MAX_COLS + c].col < MAX_COLS) {
                printf("%c ", aliens[r * MAX_COLS + c].row + 1, aliens[r * MAX_COLS + c].col + 1);
            } else {
                printf("  ");
            }
        }

        printf("\n");
    }
}