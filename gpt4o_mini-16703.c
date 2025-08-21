//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define FORWARD 'w'
#define BACKWARD 's'
#define LEFT 'a'
#define RIGHT 'd'
#define STOP 'x'

#define MAX_VEHICLES 5

typedef struct {
    int id;
    int x, y;
    char direction; // 'N', 'E', 'S', 'W'
} Vehicle;

Vehicle vehicles[MAX_VEHICLES];

void initializeVehicles() {
    for (int i = 0; i < MAX_VEHICLES; i++) {
        vehicles[i].id = i + 1;
        vehicles[i].x = 0;
        vehicles[i].y = 0;
        vehicles[i].direction = 'N'; // All start facing North
    }
}

void displayVehicles() {
    printf("\nCurrent Positions of Vehicles:\n");
    for (int i = 0; i < MAX_VEHICLES; i++) {
        printf("Vehicle %d: Position (%d, %d) facing %c\n", 
                vehicles[i].id, vehicles[i].x, vehicles[i].y, vehicles[i].direction);
    }
    printf("\n");
}

void moveVehicle(Vehicle *vehicle, char command) {
    switch (command) {
        case FORWARD:
            switch (vehicle->direction) {
                case 'N': vehicle->y++; break;
                case 'E': vehicle->x++; break;
                case 'S': vehicle->y--; break;
                case 'W': vehicle->x--; break;
            }
            break;
        case BACKWARD:
            switch (vehicle->direction) {
                case 'N': vehicle->y--; break;
                case 'E': vehicle->x--; break;
                case 'S': vehicle->y++; break;
                case 'W': vehicle->x++; break;
            }
            break;
        case LEFT:
            switch (vehicle->direction) {
                case 'N': vehicle->direction = 'W'; break;
                case 'E': vehicle->direction = 'N'; break;
                case 'S': vehicle->direction = 'E'; break;
                case 'W': vehicle->direction = 'S'; break;
            }
            break;
        case RIGHT:
            switch (vehicle->direction) {
                case 'N': vehicle->direction = 'E'; break;
                case 'E': vehicle->direction = 'S'; break;
                case 'S': vehicle->direction = 'W'; break;
                case 'W': vehicle->direction = 'N'; break;
            }
            break;
        case STOP:
            printf("Vehicle %d has stopped.\n", vehicle->id);
            break;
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
    initializeVehicles();
    char command;
    printf("Welcome to the Remote Control Vehicle Simulator!\n");
    printf("Control your vehicles using the following commands:\n");
    printf("w - move forward, s - move backward, a - turn left, d - turn right, x - stop\n");
    printf("Press 'q' to exit the simulation.\n");

    while (1) {
        if (kbhit()) {
            command = getchar();
            if (command == 'q') {
                printf("Exiting simulation. Goodbye!\n");
                break;
            }

            for (int i = 0; i < MAX_VEHICLES; i++) {
                moveVehicle(&vehicles[i], command);
            }
            displayVehicles();
        }

        usleep(500000); // Reduce CPU usage
    }

    return 0;
}