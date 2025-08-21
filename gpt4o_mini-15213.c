//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10

typedef struct {
    int x;
    int y;
} Vehicle;

void clearScreen() {
    printf("\033[H\033[J");
}

void printMap(Vehicle vehicle) {
    clearScreen();
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            if (i == vehicle.y && j == vehicle.x) {
                printf("V");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    char ch;
    int oldfdes;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    ch = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }

    return 0;
}

void moveVehicle(Vehicle *vehicle, char direction) {
    switch (direction) {
        case 'w': // forward
            if (vehicle->y > 0) {
                vehicle->y--;
            }
            break;
        case 's': // backward
            if (vehicle->y < MAP_HEIGHT - 1) {
                vehicle->y++;
            }
            break;
        case 'a': // left
            if (vehicle->x > 0) {
                vehicle->x--;
            }
            break;
        case 'd': // right
            if (vehicle->x < MAP_WIDTH - 1) {
                vehicle->x++;
            }
            break;
        default:
            break;
    }
}

int main() {
    Vehicle vehicle = {MAP_WIDTH / 2, MAP_HEIGHT / 2};
    char input;

    printf("Control the vehicle using keys:\n");
    printf("W: Forward\nS: Backward\nA: Left\nD: Right\nQ: Quit\n");

    while (1) {
        printMap(vehicle);
        
        if (kbhit()) {
            input = getchar();
            if (input == 'q' || input == 'Q') {
                break;
            }
            moveVehicle(&vehicle, input);
        }
        usleep(100000); // Sleep for 100ms
    }

    printf("Exiting simulation.\n");
    return 0;
}