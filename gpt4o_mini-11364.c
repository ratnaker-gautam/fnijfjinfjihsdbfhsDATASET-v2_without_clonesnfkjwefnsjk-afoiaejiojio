//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <stdbool.h>

#define MAX_NAME_LENGTH 50

// Structure to represent the Vehicle
typedef struct {
    char name[MAX_NAME_LENGTH];
    int positionX;
    int positionY;
    int speed;
} Vehicle;

// Function to initialize the vehicle
void initializeVehicle(Vehicle *v, const char *name) {
    strncpy(v->name, name, MAX_NAME_LENGTH);
    v->positionX = 0;
    v->positionY = 0;
    v->speed = 1;
    printf("Vehicle %s initialized at position (%d, %d) with speed %d.\n", v->name, v->positionX, v->positionY, v->speed);
}

// Function to read a single character from stdin
int getch() {
    struct termios oldt, newt;
    int ch;
    
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO); 
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    
    return ch;
}

// Function to move the vehicle
void moveVehicle(Vehicle *v, char direction) {
    switch (direction) {
        case 'w': // move up
            v->positionY += v->speed;
            printf("%s moved up to (%d, %d).\n", v->name, v->positionX, v->positionY);
            break;
        case 's': // move down
            v->positionY -= v->speed;
            printf("%s moved down to (%d, %d).\n", v->name, v->positionX, v->positionY);
            break;
        case 'a': // move left
            v->positionX -= v->speed;
            printf("%s moved left to (%d, %d).\n", v->name, v->positionX, v->positionY);
            break;
        case 'd': // move right
            v->positionX += v->speed;
            printf("%s moved right to (%d, %d).\n", v->name, v->positionX, v->positionY);
            break;
        default:
            printf("Invalid direction! Use 'w', 'a', 's', 'd' to move.\n");
            break;
    }
}

// Function to stop the vehicle
void stopVehicle(Vehicle *v) {
    printf("%s is stopped at (%d, %d).\n", v->name, v->positionX, v->positionY);
}

// Function to show the vehicle's status
void showStatus(Vehicle *v) {
    printf("Vehicle: %s | Position: (%d, %d) | Speed: %d\n", v->name, v->positionX, v->positionY, v->speed);
}

// Main Function
int main() {
    Vehicle *myCar = (Vehicle *)malloc(sizeof(Vehicle));
    if (myCar == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        return 1;
    }
  
    initializeVehicle(myCar, "Speedster");
  
    printf("Controls:\n 'w' - Move Up\n 's' - Move Down\n 'a' - Move Left\n 'd' - Move Right\n 'q' - Stop Vehicle\n 'e' - Show Status\n 'x' - Exit\n");

    char command;
    while (true) {
        command = getch();
        switch (command) {
            case 'w':
            case 'a':
            case 's':
            case 'd':
                moveVehicle(myCar, command);
                break;
            case 'q':
                stopVehicle(myCar);
                break;
            case 'e':
                showStatus(myCar);
                break;
            case 'x':
                free(myCar);
                printf("Exiting the vehicle simulation. Goodbye!\n");
                return 0;
            default:
                printf("Unknown command! Try again.\n");
        }
    }

    free(myCar);
    return 0;
}