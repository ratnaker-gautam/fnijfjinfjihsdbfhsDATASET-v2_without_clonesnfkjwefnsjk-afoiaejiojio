//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 80
#define HEIGHT 10
#define WIDTH 30
#define SPACES 5
#define GAP 5

void draw_box(int row, int col, int height, int width) {
    for (int i = row; i < row + height; i++) {
        for (int j = col; j < col + width; j++) {
            printf("*");
        }
        printf("\n");
    }
}

void draw_juliet(int row, int col) {
    printf("    ___\n");
    printf("   /   \\\n");
    printf("  / \\   \\\n");
    printf(" / /\\ \\  \\\n");
    printf("\\ \\/ \\ \\ \\\n");
    printf(" \\  /\\ \\ \\\n");
    printf("  \\/  \\ \\\n");
    printf("   \\___/ \n");
}

void draw_romeo(int row, int col) {
    printf("     ___\n");
    printf("    /   \\\n");
    printf("   / \\   \\\n");
    printf("  / /\\ \\  \\\n");
    printf(" / /\\ \\ \\ \\\n");
    printf("\\ \\/ \\ \\ \\\n");
    printf(" \\  /\\ \\ \\\n");
    printf("  \\/  \\ \\\n");
    printf("   \\___/ \n");
}

int main() {
    srand(time(NULL));
    int row = rand() % (ROWS - HEIGHT) + 1;
    int col = rand() % (COLS - WIDTH) + 1;

    draw_box(row, col, HEIGHT, WIDTH);
    draw_juliet(row + HEIGHT / 2 - 2, col + WIDTH / 2 - 4);
    draw_romeo(row + HEIGHT / 2 - 2, col + WIDTH / 2 + 4);

    printf("\n");
    for (int i = 0; i < SPACES; i++) {
        printf(" ");
    }
    printf("Romeo and Juliet\n");
    for (int i = 0; i < SPACES; i++) {
        printf(" ");
    }

    for (int i = 0; i < 3; i++) {
        printf("\n");
        for (int j = 0; j < COLS; j++) {
            printf("*");
        }
    }

    return 0;
}