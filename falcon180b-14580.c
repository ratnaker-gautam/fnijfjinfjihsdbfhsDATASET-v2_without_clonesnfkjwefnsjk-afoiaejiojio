//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 20

char map[ROWS][COLS] = {
    "                                                                  ",
    "                                                                  ",
    "                                                                  ",
    "                                                                  ",
    "                                                                  ",
    "                                                                  ",
    "                                                                  ",
    "                                                                  ",
    "                                                                  ",
    "                                                                  ",
    "                                                                  ",
    "                                                                  ",
    "                                                                  ",
    "                                                                  ",
    "                                                                  ",
    "                                                                  ",
    "                                                                  ",
    "                                                                  ",
    "                                                                  ",
    "                                                                  ",
};

void print_map() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

void generate_map() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            map[i][j] = rand() % 2 == 0? '.' : '#';
        }
    }
}

int main() {
    srand(time(NULL));
    generate_map();
    print_map();

    return 0;
}