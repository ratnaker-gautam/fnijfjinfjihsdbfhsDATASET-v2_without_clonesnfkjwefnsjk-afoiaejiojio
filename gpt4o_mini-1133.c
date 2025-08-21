//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define GRID_SIZE 10

typedef struct {
    int x;
    int y;
} Position;

void clearScreen() {
    printf("\033[H\033[J");
}

void displayGrid(Position pos) {
    clearScreen();
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (i == pos.y && j == pos.x) {
                printf("R "); // R for remote control vehicle
            } else {
                printf(". "); // . for empty space
            }
        }
        printf("\n");
    }
}

void moveVehicle(Position *pos, char command) {
    if (command == 'w' && pos->y > 0) {
        pos->y--; // Move up
    } else if (command == 's' && pos->y < GRID_SIZE - 1) {
        pos->y++; // Move down
    } else if (command == 'a' && pos->x > 0) {
        pos->x--; // Move left
    } else if (command == 'd' && pos->x < GRID_SIZE - 1) {
        pos->x++; // Move right
    }
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    int c = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    if(c != EOF) {
        ungetc(c, stdin);
        return 1;
    }
    return 0;
}

int main() {
    Position car = { GRID_SIZE / 2, GRID_SIZE / 2 }; // Start in the middle of the grid
    char command;

    printf("Control the remote control vehicle!\n");
    printf("Use 'w' for up, 's' for down, 'a' for left, 'd' for right. Press 'q' to quit.\n");

    while (1) {
        displayGrid(car);
        usleep(200000); // Sleep for a short duration to slow down the loop

        if (kbhit()) {
            command = getchar();
            if (command == 'q') {
                break; // Quit the loop
            }
            moveVehicle(&car, command);
        }
    }

    printf("Simulation ended. Goodbye!\n");
    return 0;
}