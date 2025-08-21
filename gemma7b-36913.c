//Gemma-7B DATASET v1.0 Category: Table Game ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    // The clock strikes midnight, the dice roll is initiated
    srand(time(NULL));
    int roll = rand() % 6 + 1;
    // A hidden treasure awaits discovery
    int map[5][5] = {{0, 0, 1, 0, 0},
                           {0, 0, 1, 0, 0},
                           {0, 0, 1, 0, 0},
                           {0, 0, 1, 0, 0},
                           {1, 0, 0, 0, 0}};
    // The adventurer's path unfolds
    int x = 2, y = 2, direction = 0;
    // A perilous journey through the labyrinth of fate
    while (map[x][y] != 1) {
        switch (direction) {
            case 0:
                x--;
                break;
            case 1:
                y++;
                break;
            case 2:
                x++;
                break;
            case 3:
                y--;
                break;
        }
        // The die roll guides the way
        if (roll == 1) {
            direction = 0;
        } else if (roll == 2) {
            direction = 1;
        } else if (roll == 3) {
            direction = 2;
        } else if (roll == 4) {
            direction = 3;
        } else if (roll == 5) {
            direction = (direction + 1) % 4;
        } else if (roll == 6) {
            direction = (direction - 1) % 4;
        }
        // The adventurer presses onward, seeking the prize
        map[x][y] = 1;
    }
    // The hidden treasure is discovered, the journey ends
    printf("Congratulations! You have found the hidden treasure!");
    return 0;
}