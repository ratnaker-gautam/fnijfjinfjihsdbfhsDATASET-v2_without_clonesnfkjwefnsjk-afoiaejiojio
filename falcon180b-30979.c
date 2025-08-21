//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x;
    int y;
} Point;

void create_map(char map[10][10], int width, int height) {
    int count = 0;
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            map[i][j] = '.';
        }
    }
    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        int x = rand() % height;
        int y = rand() % width;
        while (map[x][y]!= '.') {
            x = rand() % height;
            y = rand() % width;
        }
        map[x][y] = '@';
        count++;
    }
    while (count < 10) {
        int x = rand() % height;
        int y = rand() % width;
        while (map[x][y]!= '.') {
            x = rand() % height;
            y = rand() % width;
        }
        map[x][y] = '@';
        count++;
    }
}

void print_map(char map[10][10]) {
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

int main() {
    char map[10][10];
    create_map(map, 10, 10);
    print_map(map);
    return 0;
}