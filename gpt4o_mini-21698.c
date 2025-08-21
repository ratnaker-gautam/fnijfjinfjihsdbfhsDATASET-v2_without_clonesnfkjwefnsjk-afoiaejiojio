//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>  // For sleep()
#include <termios.h> // To use terminal settings
#include <fcntl.h>   // For non-blocking input

#define MAP_WIDTH 20
#define MAP_HEIGHT 10

typedef struct {
    int x;
    int y;
    char direction; // 'N', 'E', 'S', 'W'
} Vehicle;

void clearScreen() {
    printf("\033[H\033[J");
}

void displayMap(Vehicle *vehicle) {
    clearScreen();
    for(int i = 0; i < MAP_HEIGHT; i++) {
        for(int j = 0; j < MAP_WIDTH; j++) {
            if (i == vehicle->y && j == vehicle->x) {
                printf("V "); // Vehicle representation
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
}

void initializeVehicle(Vehicle *vehicle) {
    vehicle->x = MAP_WIDTH / 2;
    vehicle->y = MAP_HEIGHT / 2;
    vehicle->direction = 'N'; // Start facing North
}

void moveForward(Vehicle *vehicle) {
    switch(vehicle->direction) {
        case 'N': if(vehicle->y > 0) vehicle->y--; break;
        case 'E': if(vehicle->x < MAP_WIDTH - 1) vehicle->x++; break;
        case 'S': if(vehicle->y < MAP_HEIGHT - 1) vehicle->y++; break;
        case 'W': if(vehicle->x > 0) vehicle->x--; break;
    }
}

void moveBackward(Vehicle *vehicle) {
    switch(vehicle->direction) {
        case 'N': if(vehicle->y < MAP_HEIGHT - 1) vehicle->y++; break;
        case 'E': if(vehicle->x > 0) vehicle->x--; break;
        case 'S': if(vehicle->y > 0) vehicle->y--; break;
        case 'W': if(vehicle->x < MAP_WIDTH - 1) vehicle->x++; break;
    }
}

void turnLeft(Vehicle *vehicle) {
    switch(vehicle->direction) {
        case 'N': vehicle->direction = 'W'; break;
        case 'E': vehicle->direction = 'N'; break;
        case 'S': vehicle->direction = 'E'; break;
        case 'W': vehicle->direction = 'S'; break;
    }
}

void turnRight(Vehicle *vehicle) {
    switch(vehicle->direction) {
        case 'N': vehicle->direction = 'E'; break;
        case 'E': vehicle->direction = 'S'; break;
        case 'S': vehicle->direction = 'W'; break;
        case 'W': vehicle->direction = 'N'; break;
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
    
    int ch = getchar();
    
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    
    return 0;
}

int main() {
    Vehicle vehicle;
    initializeVehicle(&vehicle);
    char command;

    printf("Welcome to the Remote Control Vehicle Simulation!\n");
    printf("Commands: W (forward), S (backward), A (turn left), D (turn right), Q (exit)\n");

    while(1) {
        displayMap(&vehicle);
        if (kbhit()) {
            command = getchar();
            switch(command) {
                case 'w':
                case 'W': moveForward(&vehicle); break;
                case 's':
                case 'S': moveBackward(&vehicle); break;
                case 'a':
                case 'A': turnLeft(&vehicle); break;
                case 'd':
                case 'D': turnRight(&vehicle); break;
                case 'q':
                case 'Q': printf("Exiting simulation...\n"); return 0;
                default: printf("Invalid command\n");
            }
        }
        usleep(250000); // Pause to slow down the loop for better visibility
    }

    return 0;
}