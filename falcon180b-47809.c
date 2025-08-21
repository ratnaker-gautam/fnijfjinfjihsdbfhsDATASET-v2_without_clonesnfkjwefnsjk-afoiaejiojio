//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 21
#define WIDTH 41

char map[HEIGHT][WIDTH];

void init_map() {
    int i, j;
    srand(time(NULL));

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            map[i][j] = rand() % 3;
        }
    }
}

void print_map() {
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (map[i][j] == 0) {
                printf(" ");
            } else if (map[i][j] == 1) {
                printf("#");
            } else {
                printf("*");
            }
        }
        printf("\n");
    }
}

int main() {
    int i, j, k = 0;

    init_map();

    while (1) {
        system("clear");
        print_map();

        for (i = 0; i < HEIGHT; i++) {
            for (j = 0; j < WIDTH; j++) {
                if (map[i][j] == 1) {
                    map[i][j] = 0;
                } else if (map[i][j] == 2) {
                    map[i][j] = 1;
                } else if (map[i][j] == 0) {
                    if ((i > 0 && map[i - 1][j] == 1) ||
                            (i < HEIGHT - 1 && map[i + 1][j] == 1) ||
                            (j > 0 && map[i][j - 1] == 1) ||
                            (j < WIDTH - 1 && map[i][j + 1] == 1)) {
                        map[i][j] = k;
                        k++;
                    }
                }
            }
        }

        if (k == 0) {
            break;
        }
    }

    return 0;
}