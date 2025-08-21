//Falcon2-11B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

enum {
    ROCK = 0,
    PAPER,
    SCISSORS
};

enum {
    LEFT = 0,
    RIGHT,
    DOWN,
    UP
};

int main(void) {
    int i, j, k;
    int map[50][50];
    int startx, starty;
    int endx, endy;
    int step = 0;
    int dir = LEFT;
    int dir_changed = 0;

    srand(time(0));

    for (i = 0; i < 50; i++) {
        for (j = 0; j < 50; j++) {
            map[i][j] = 0;
        }
    }

    startx = rand() % 49;
    starty = rand() % 49;
    endx = rand() % 49;
    endy = rand() % 49;

    map[startx][starty] = 1;
    map[endx][endy] = 2;

    for (i = 0; i < 50; i++) {
        for (j = 0; j < 50; j++) {
            printf("%d ", map[i][j]);
        }
        printf("\n");
    }

    while (step < 10000) {
        if (dir_changed == 0) {
            printf("You are in a %d-directional hallway. You see a door at the end of the hall.\n", dir);
        }

        if (dir == LEFT || dir == RIGHT) {
            if (map[startx + dir][starty] == 0) {
                startx += dir;
                map[startx][starty] = 1;
            } else if (map[startx + dir][starty] == 1) {
                map[startx][starty] = 1;
                step++;
                if (map[endx][endy] == 2) {
                    printf("Congratulations! You won the game!\n");
                    break;
                } else {
                    dir = RIGHT;
                }
            } else if (map[startx + dir][starty] == 2) {
                map[startx][starty] = 1;
                step++;
                if (map[endx][endy] == 2) {
                    printf("Congratulations! You won the game!\n");
                    break;
                } else {
                    dir = LEFT;
                }
            }
        } else if (dir == UP || dir == DOWN) {
            if (map[startx][starty + dir] == 0) {
                starty += dir;
                map[startx][starty] = 1;
            } else if (map[startx][starty + dir] == 1) {
                map[startx][starty] = 1;
                step++;
                if (map[endx][endy] == 2) {
                    printf("Congratulations! You won the game!\n");
                    break;
                } else {
                    dir = DOWN;
                }
            } else if (map[startx][starty + dir] == 2) {
                map[startx][starty] = 1;
                step++;
                if (map[endx][endy] == 2) {
                    printf("Congratulations! You won the game!\n");
                    break;
                } else {
                    dir = UP;
                }
            }
        } else {
            dir_changed = 1;
        }

        if (step % 100 == 0) {
            printf("Step %d.\n", step);
        }

        for (i = 0; i < 50; i++) {
            for (j = 0; j < 50; j++) {
                printf("%d ", map[i][j]);
            }
            printf("\n");
        }
    }

    return 0;
}