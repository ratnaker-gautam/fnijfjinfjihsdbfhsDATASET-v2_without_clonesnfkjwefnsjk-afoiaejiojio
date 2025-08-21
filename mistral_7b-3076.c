//MISTRAL-7B DATASET v1.0 Category: Pattern printing ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 11
#define HEIGHT 11
#define LEFT_BORDER 2
#define TOP_BORDER 2
#define RIGHT_BORDER (WIDTH - 2)
#define BOTTOM_BORDER (HEIGHT - 2)
#define MAX_NUM 10

void print_spiral(int array[HEIGHT][WIDTH], int num) {
    int top = 0;
    int bottom = HEIGHT - 1;
    int left = 0;
    int right = WIDTH - 1;

    int dir = 0;

    int count = 0;

    while (count < num * num) {
        for (int i = left; i <= right && count < num * num; i++) {
            printf("%d ", array[top][i]);
            count++;
        }
        top++;

        for (int i = top; i <= bottom && count < num * num; i++) {
            printf("%d ", array[i][right]);
            count++;
        }
        right--;

        for (int i = right; i >= left && count < num * num; i--) {
            printf("%d ", array[bottom][i]);
            count++;
        }
        bottom--;

        for (int i = bottom; i >= top && count < num * num; i--) {
            printf("%d ", array[i][left]);
            count++;
        }
        left++;

        dir++;
        if (dir > 3) {
            dir = 0;
        }

        top += dir == 0 ? 1 : -1;
        bottom += dir == 1 ? 1 : -1;
        left += dir == 2 ? 1 : -1;
        right += dir == 3 ? 1 : -1;
    }
}

int main() {
    int array[HEIGHT][WIDTH];

    srand(time(NULL));

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            array[i][j] = rand() % MAX_NUM + 1;
        }
    }

    printf("\033[2J"); // Clear the terminal
    printf("\033[%d;%dH", TOP_BORDER, LEFT_BORDER); // Set the cursor position

    print_spiral(array, MAX_NUM);

    return 0;
}