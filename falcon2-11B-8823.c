//Falcon2-11B DATASET v1.0 Category: Terminal Based Game ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(int argc, char *argv[]) {
    srand(time(NULL));
    int x = 0;
    int y = 0;
    int width = 30;
    int height = 20;
    int i, j;
    char c;

    printf("Welcome to the terminal-based game! \n");
    printf("The goal is to navigate through a maze and find the exit.\n");

    while (1) {
        printf("You are at position (%d,%d).\n", x, y);
        printf("You can move up, down, left or right.\n");
        printf("What direction do you want to move in? (u, d, l, r): ");
        c = getchar();
        if (c == 'u') {
            if (y > 0) {
                y--;
            } else {
                printf("You can't move that way!\n");
            }
        } else if (c == 'd') {
            if (y < height - 1) {
                y++;
            } else {
                printf("You can't move that way!\n");
            }
        } else if (c == 'l') {
            if (x > 0) {
                x--;
            } else {
                printf("You can't move that way!\n");
            }
        } else if (c == 'r') {
            if (x < width - 1) {
                x++;
            } else {
                printf("You can't move that way!\n");
            }
        } else {
            printf("Invalid input!\n");
        }

        for (i = 0; i < height; i++) {
            for (j = 0; j < width; j++) {
                if (x == j && y == i) {
                    printf("X");
                } else {
                    printf("_");
                }
            }
            printf("\n");
        }
        printf("------------------------------\n");

        if (x == 0 && y == 0) {
            printf("Congratulations! You found the exit!\n");
            break;
        }
    }

    return 0;
}