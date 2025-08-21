//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 20

char house[ROWS][COLS] = {
    "                                ",
    "                                ",
    "                                ",
    "                                ",
    "                                ",
    "                                ",
    "                                ",
    "                                ",
    "                                ",
    "                                "
};

void drawHouse() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%c", house[i][j]);
        }
        printf("\n");
    }
}

void generateHouse() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            house[i][j] = rand() % 2? '.' : '#';
        }
    }
}

int main() {
    srand(time(NULL));
    generateHouse();

    while (1) {
        system("clear");
        drawHouse();
        printf("\nPress any key to regenerate the house...\n");
        getchar();
        generateHouse();
    }

    return 0;
}