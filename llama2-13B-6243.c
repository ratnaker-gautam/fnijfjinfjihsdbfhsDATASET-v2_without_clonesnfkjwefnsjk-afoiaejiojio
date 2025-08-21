//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TABLE_ROWS 10
#define TABLE_COLS 10
#define TILE_VALUES 4

typedef struct {
    int value;
    int row;
    int col;
} tile_t;

tile_t tiles[TABLE_ROWS][TABLE_COLS];
int score = 0;

void init_tiles(void) {
    int i, j;
    for (i = 0; i < TABLE_ROWS; i++) {
        for (j = 0; j < TABLE_COLS; j++) {
            tiles[i][j].value = (i + j) % 2 ? 2 : 4;
            tiles[i][j].row = i;
            tiles[i][j].col = j;
        }
    }
}

void update_tiles(void) {
    int i, j, k;
    for (i = 0; i < TABLE_ROWS; i++) {
        for (j = 0; j < TABLE_COLS; j++) {
            for (k = 0; k < TILE_VALUES; k++) {
                if (tiles[i][j].value == k) {
                    int row = tiles[i][j].row;
                    int col = tiles[i][j].col;
                    int value = tiles[i][j].value;
                    for (int l = -1; l <= 1; l++) {
                        for (int m = -1; m <= 1; m++) {
                            if (l == 0 && m == 0) continue;
                            int new_row = row + l;
                            int new_col = col + m;
                            if (new_row < 0 || new_row >= TABLE_ROWS || new_col < 0 || new_col >= TABLE_COLS) continue;
                            if (tiles[new_row][new_col].value == value) {
                                tiles[new_row][new_col].value += value;
                                score += value;
                                break;
                            }
                        }
                    }
                    break;
                }
            }
        }
    }
}

void draw_tiles(void) {
    int i, j;
    for (i = 0; i < TABLE_ROWS; i++) {
        for (j = 0; j < TABLE_COLS; j++) {
            printf("%d ", tiles[i][j].value);
        }
        printf("\n");
    }
}

int main(void) {
    srand(time(NULL));
    init_tiles();
    for (int i = 0; i < 10; i++) {
        update_tiles();
        draw_tiles();
    }
    printf("Final score: %d\n", score);
    return 0;
}