//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define SPEED 2

// Function to print the drone
void drawDrone(int x, int y) {
    printf("\e[H");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                printf("\e[34m#\e[0m");
            } else if (i == y && j == x) {
                printf("\e[31m@\e[0m");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

// Function to move the drone
void moveDrone(int *x, int *y, char direction) {
    switch (direction) {
        case 'w':
            (*y)--;
            break;
        case 'a':
            (*x)--;
            break;
        case's':
            (*y)++;
            break;
        case 'd':
            (*x)++;
            break;
        default:
            break;
    }
}

// Function to check if the drone has crashed
int checkCollision(int x, int y) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
        return 1;
    }
    return 0;
}

// Function to control the drone
void controlDrone(int *x, int *y, char input) {
    if (input == 'f') {
        moveDrone(x, y, 'w');
    } else if (input == 'b') {
        moveDrone(x, y,'s');
    } else if (input == 'l') {
        moveDrone(x, y, 'a');
    } else if (input == 'r') {
        moveDrone(x, y, 'd');
    }
}

int main() {
    srand(time(NULL));
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;

    while (1) {
        system("clear");
        drawDrone(x, y);
        printf("\e[31mUse w, a, s, d to control the drone.\e[0m\n");
        char input = getchar();
        controlDrone(&x, &y, input);
        if (checkCollision(x, y)) {
            printf("\e[31mThe drone has crashed!\e[0m\n");
            break;
        }
    }

    return 0;
}