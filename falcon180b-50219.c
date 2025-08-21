//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define R 0
#define G 1
#define B 2

#define BLACK 0
#define RED 1
#define GREEN 2
#define YELLOW 3
#define BLUE 4
#define MAGENTA 5
#define CYAN 6
#define WHITE 7

void init() {
    srand(time(NULL));
}

int getRandomColor() {
    return rand() % 7;
}

void drawRoom(int x, int y, int color) {
    printf("\033[38;5;%dm ", color);
    for (int i = 0; i < 10; i++) {
        printf("\033[38;5;%dm ", color);
    }
    printf("\033[0m\n");
}

void drawDoor(int x, int y, int color) {
    printf("\033[38;5;%dm  ", color);
    printf("\033[38;5;%dm ", color);
    printf("\033[38;5;%dm\n", color);
}

void drawHauntedHouse() {
    int x = 0, y = 0;
    while (y < 10) {
        for (int i = 0; i < 10; i++) {
            if (i == 0 || i == 9) {
                drawRoom(x, y, BLACK);
            } else {
                int color = getRandomColor();
                drawRoom(x, y, color);
            }
        }
        if (x == 0 || x == 9) {
            drawDoor(x, y, YELLOW);
        } else {
            int color = getRandomColor();
            drawDoor(x, y, color);
        }
        y++;
    }
}

int main() {
    init();
    drawHauntedHouse();
    return 0;
}