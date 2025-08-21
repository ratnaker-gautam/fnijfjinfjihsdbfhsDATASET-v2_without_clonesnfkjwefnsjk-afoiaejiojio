//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 40
#define MAX_RAIN 100
#define MAX_THUNDER 5

typedef struct {
    int x, y;
    int age;
    int lifespan;
} Cell;

typedef struct {
    int x, y;
    int size;
} Thunder;

void init_weather(Cell grid[HEIGHT][WIDTH], Thunder thunder[MAX_THUNDER]) {
    srand(time(NULL));

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j].x = i;
            grid[i][j].y = j;
            grid[i][j].age = rand() % 100;
            grid[i][j].lifespan = rand() % 100 + 1;
        }
    }

    for (int i = 0; i < MAX_THUNDER; i++) {
        thunder[i].x = rand() % WIDTH;
        thunder[i].y = rand() % HEIGHT;
        thunder[i].size = rand() % 5 + 1;
    }
}

void print_weather(Cell grid[HEIGHT][WIDTH], Thunder thunder[MAX_THUNDER]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j].age % 10 == 0) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    for (int i = 0; i < MAX_THUNDER; i++) {
        for (int j = 0; j < thunder[i].size; j++) {
            for (int k = 0; k < thunder[i].size; k++) {
                if ((thunder[i].x + j - 1 >= 0 && thunder[i].x + j - 1 < WIDTH) &&
                    (thunder[i].y + k - 1 >= 0 && thunder[i].y + k - 1 < HEIGHT)) {
                    printf("X");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }
    }
}

int main() {
    Cell grid[HEIGHT][WIDTH];
    Thunder thunder[MAX_THUNDER];

    init_weather(grid, thunder);

    while (1) {
        system("clear");
        print_weather(grid, thunder);
        usleep(100000);
    }

    return 0;
}