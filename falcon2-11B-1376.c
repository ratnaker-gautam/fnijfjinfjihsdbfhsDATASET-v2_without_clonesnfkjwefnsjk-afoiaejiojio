//Falcon2-11B DATASET v1.0 Category: Pac-Man Game Clone ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

void pacman(int x, int y, int dir, int score);
void ghost(int x, int y, int dir, int score);

int main() {
    int x = 0, y = 0, dir = 1, score = 0;

    while (1) {
        switch (dir) {
            case 1:
                pacman(x, y, dir, score);
                break;
            case 2:
                ghost(x, y, dir, score);
                break;
            default:
                printf("Invalid direction!\n");
        }
    }

    return 0;
}

void pacman(int x, int y, int dir, int score) {
    if (dir == 1) {
        x++;
    } else if (dir == 2) {
        y++;
    } else if (dir == 3) {
        x--;
    } else if (dir == 4) {
        y--;
    }

    if (x < 0 || x > 20 || y < 0 || y > 20) {
        dir = 0;
    } else {
        score++;
        printf("Score: %d\n", score);
    }
}

void ghost(int x, int y, int dir, int score) {
    if (dir == 1) {
        x--;
    } else if (dir == 2) {
        y--;
    } else if (dir == 3) {
        x++;
    } else if (dir == 4) {
        y++;
    }

    if (x < 0 || x > 20 || y < 0 || y > 20) {
        dir = 0;
    } else {
        score--;
        printf("Score: %d\n", score);
    }
}