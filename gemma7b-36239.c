//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 5
#define HEIGHT 5

#define PAC_MAN_SIZE 3

typedef struct Pacman {
    int x;
    int y;
    int direction;
} Pacman;

Pacman pacman;

void draw_pacman(Pacman pac) {
    int x = pac.x;
    int y = pac.y;

    for (int i = x - PAC_MAN_SIZE / 2; i <= x + PAC_MAN_SIZE / 2; i++) {
        for (int j = y - PAC_MAN_SIZE / 2; j <= y + PAC_MAN_SIZE / 2; j++) {
            if (i == x && j == y) {
                printf("O ");
            } else {
                printf(". ");
            }
        }
    }
    printf("\n");
}

void move_pacman(Pacman pac) {
    switch (pac.direction) {
        case 0:
            pac.x++;
            break;
        case 1:
            pac.y++;
            break;
        case 2:
            pac.x--;
            break;
        case 3:
            pac.y--;
            break;
    }
}

int main() {
    pacman.x = WIDTH / 2;
    pacman.y = HEIGHT / 2;
    pacman.direction = 0;

    for (int i = 0; i < 100; i++) {
        move_pacman(pacman);
        draw_pacman(pacman);
    }

    return 0;
}