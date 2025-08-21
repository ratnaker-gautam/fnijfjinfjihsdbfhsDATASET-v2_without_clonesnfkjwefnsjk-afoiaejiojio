//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24

void draw_vehicle(int x, int y) {
    printf("\x1b[H\x1b[2J"); // clear screen
    printf("\x1b[0;0H"); // move cursor to top left
    printf("  +-----+");
    printf(" /|     |\\");
    printf(" \\|     |/");
    printf("  \\     /");
    printf("   \\   /");
    printf("    \\ /");
    printf("     \\/");
    printf("\n");
    printf("\x1b[0;%dH", y); // move cursor to vehicle position
    printf("O");
}

void move_vehicle(int direction, int speed, int *x, int *y) {
    switch (direction) {
        case 0: // up
            *y -= speed;
            break;
        case 1: // down
            *y += speed;
            break;
        case 2: // left
            *x -= speed;
            break;
        case 3: // right
            *x += speed;
            break;
        default:
            break;
    }
}

int main() {
    srand(time(NULL));

    int x = 0, y = 0;
    int speed = 1;
    int direction = rand() % 4; // random starting direction

    while (1) {
        system("clear"); // clear terminal
        draw_vehicle(x, y);

        int key = getchar();

        switch (key) {
            case 'w':
            case 'W':
                direction = 0; // up
                break;
            case's':
            case 'S':
                direction = 1; // down
                break;
            case 'a':
            case 'A':
                direction = 2; // left
                break;
            case 'd':
            case 'D':
                direction = 3; // right
                break;
            case 'q':
            case 'Q':
                return 0;
            default:
                break;
        }

        move_vehicle(direction, speed, &x, &y);

        usleep(100000); // delay for smoother animation
    }

    return 0;
}