//Gemma-7B DATASET v1.0 Category: Procedural Space Adventure ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_Players 4

typedef struct Ship {
    char name[20];
    int size;
    int position[2];
    int direction;
} Ship;

Ship ships[MAX_Players];

void initializeShips() {
    for (int i = 0; i < MAX_Players; i++) {
        ships[i].size = rand() % 3 + 1;
        ships[i].position[0] = rand() % 10;
        ships[i].position[1] = rand() % 10;
        ships[i].direction = rand() % 4;
    }
}

void moveShips() {
    for (int i = 0; i < MAX_Players; i++) {
        switch (ships[i].direction) {
            case 0:
                ships[i].position[0]++;
                break;
            case 1:
                ships[i].position[0]--;
                break;
            case 2:
                ships[i].position[1]++;
                break;
            case 3:
                ships[i].position[1]--;
                break;
        }
    }
}

void printShips() {
    for (int i = 0; i < MAX_Players; i++) {
        printf("%s (%d) at (%d, %d) moving in direction %d\n", ships[i].name, ships[i].size, ships[i].position[0], ships[i].position[1], ships[i].direction);
    }
}

int main() {
    initializeShips();
    moveShips();
    printShips();

    return 0;
}