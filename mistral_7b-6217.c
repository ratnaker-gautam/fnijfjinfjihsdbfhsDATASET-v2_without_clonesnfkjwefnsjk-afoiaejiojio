//MISTRAL-7B DATASET v1.0 Category: Pattern printing ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define WIDTH 11
#define HEIGHT 11

typedef struct {
    int x, y;
} point;

void print_spiral(int matrix[WIDTH][HEIGHT], point start) {
    int direction = 0;
    point current = start;
    int visited[WIDTH][HEIGHT] = {0};
    visited[start.x][start.y] = 1;

    int num_elements = 1;
    int top = 0;
    int bottom = HEIGHT - 1;
    int left = 0;
    int right = WIDTH - 1;

    while (num_elements < WIDTH * HEIGHT) {
        switch (direction) {
            case 0:
                if (current.y > left && visited[current.x][current.y - 1] == 0) {
                    current.y--;
                    printf("%d ", matrix[current.x][current.y]);
                    visited[current.x][current.y] = 1;
                    num_elements++;
                } else {
                    direction++;
                }
                break;
            case 1:
                if (current.x < right && visited[current.x + 1][current.y] == 0) {
                    current.x++;
                    printf("%d ", matrix[current.x][current.y]);
                    visited[current.x][current.y] = 1;
                    num_elements++;
                } else {
                    direction++;
                }
                break;
            case 2:
                if (current.y < bottom && visited[current.x][current.y + 1] == 0) {
                    current.y++;
                    printf("%d ", matrix[current.x][current.y]);
                    visited[current.x][current.y] = 1;
                    num_elements++;
                } else {
                    direction++;
                }
                break;
            case 3:
                if (current.x > top && visited[current.x - 1][current.y] == 0) {
                    current.x--;
                    printf("%d ", matrix[current.x][current.y]);
                    visited[current.x][current.y] = 1;
                    num_elements++;
                } else {
                    direction = 0;
                    top++;
                    left--;
                    right--;
                    bottom--;
                }
                break;
        }
    }

    printf("\n");
}

void initialize_matrix(int matrix[WIDTH][HEIGHT]) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            matrix[i][j] = i * HEIGHT + j + 1;
        }
    }
}

int main() {
    int matrix[WIDTH][HEIGHT];
    initialize_matrix(matrix);

    point start = {0, 0};
    print_spiral(matrix, start);

    return 0;
}