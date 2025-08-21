//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define SITE_NUM 100
#define ROW_NUM 10
#define COL_NUM 10

typedef struct {
    int row, col;
} Point;

bool site[SITE_NUM];
bool grid[ROW_NUM][COL_NUM];

void print_grid() {
    int i, j;
    for (i = 0; i < ROW_NUM; i++) {
        for (j = 0; j < COL_NUM; j++) {
            printf(grid[i][j] ? "#" : ".");
        }
        printf("\n");
    }
}

void open_neighbors(int r, int c) {
    int i, j;
    for (i = r - 1; i <= r + 1; i++) {
        for (j = c - 1; j <= c + 1; j++) {
            if (i >= 0 && i < ROW_NUM && j >= 0 && j < COL_NUM &&
                grid[i][j] && !site[i * COL_NUM + j]) {
                site[i * COL_NUM + j] = true;
                open_neighbors(i, j);
            }
        }
    }
}

bool simulate() {
    int i, j;
    int open_sites = 0;
    bool flag = false;

    memset(site, 0, sizeof(site));
    for (i = 0; i < ROW_NUM; i++) {
        for (j = 0; j < COL_NUM; j++) {
            if (grid[i][j] && !site[i * COL_NUM + j]) {
                open_sites++;
                open_neighbors(i, j);
            }
        }
    }

    if (open_sites == 0) {
        flag = true;
    }

    return flag;
}

int main() {
    int i, j;
    bool random_site;

    srand(time(NULL));

    memset(grid, 0, sizeof(grid));

    for (i = 0; i < ROW_NUM; i++) {
        for (j = 0; j < COL_NUM; j++) {
            random_site = rand() % 2;
            grid[i][j] = random_site;
        }
    }

    while (!simulate()) {
        print_grid();
        printf("Open sites: %d\n", count_open_sites());
        printf("Press any key to continue...\n");
        getchar();
        memset(site, 0, sizeof(site));
    }

    printf("Percolation occurs!\n");

    return 0;
}

int count_open_sites() {
    int i, j, count = 0;

    for (i = 0; i < ROW_NUM; i++) {
        for (j = 0; j < COL_NUM; j++) {
            if (site[i * COL_NUM + j]) {
                count++;
            }
        }
    }

    return count;
}