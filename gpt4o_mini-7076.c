//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define MAX_VEHICLES 5
#define COMMAND_BUFFER_LENGTH 100

typedef struct {
    char name[50];
    int speed;  // Speed levels from 0 to 10
    int position; // Position on a simulated line (0 to 100)
} Vehicle;

typedef struct {
    Vehicle vehicles[MAX_VEHICLES];
    int count;
} Fleet;

Fleet fleet;

void initializeFleet() {
    strcpy(fleet.vehicles[0].name, "Racing Car");
    fleet.vehicles[0].speed = 0;
    fleet.vehicles[0].position = 0;
    
    strcpy(fleet.vehicles[1].name, "Monster Truck");
    fleet.vehicles[1].speed = 0;
    fleet.vehicles[1].position = 0;
    
    strcpy(fleet.vehicles[2].name, "Drone");
    fleet.vehicles[2].speed = 0;
    fleet.vehicles[2].position = 0;

    strcpy(fleet.vehicles[3].name, "Speedboat");
    fleet.vehicles[3].speed = 0;
    fleet.vehicles[3].position = 0;

    strcpy(fleet.vehicles[4].name, "Hovercraft");
    fleet.vehicles[4].speed = 0;
    fleet.vehicles[4].position = 0;
    
    fleet.count = MAX_VEHICLES;
}

void displayFleet() {
    printf("\n*** Current Fleet Status ***\n");
    for (int i = 0; i < fleet.count; i++) {
        printf("%s | Speed: %d | Position: %d%%\n", 
               fleet.vehicles[i].name, 
               fleet.vehicles[i].speed, 
               fleet.vehicles[i].position);
    }
    printf("*************************\n");
}

void setSpeed(int vehicleIndex, int speed) {
    if (vehicleIndex < 0 || vehicleIndex >= MAX_VEHICLES) {
        printf("Invalid vehicle index!\n");
        return;
    }
    if (speed < 0 || speed > 10) {
        printf("Speed must be between 0 and 10.\n");
        return;
    }
    fleet.vehicles[vehicleIndex].speed = speed;
}

void moveVehicles() {
    for (int i = 0; i < fleet.count; i++) {
        fleet.vehicles[i].position += fleet.vehicles[i].speed;
        if (fleet.vehicles[i].position > 100) {
            fleet.vehicles[i].position = 100; // Cap at max position
        }
    }
}

void clearScreen() {
#ifdef __linux__
    system("clear");
#endif
#ifdef _WIN32
    system("CLS");
#endif
}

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

void displayInstructions() {
    printf("Instructions:\n");
    printf("Press '1' to set 'Racing Car' speed (0-10)\n");
    printf("Press '2' to set 'Monster Truck' speed (0-10)\n");
    printf("Press '3' to set 'Drone' speed (0-10)\n");
    printf("Press '4' to set 'Speedboat' speed (0-10)\n");
    printf("Press '5' to set 'Hovercraft' speed (0-10)\n");
    printf("Press 'm' to move vehicles\n");
    printf("Press 'd' to display fleet status\n");
    printf("Press 'q' to quit\n");
}

int main() {
    char command[COMMAND_BUFFER_LENGTH];
    int vehicleIndex, speed;

    initializeFleet();
    
    while (1) {
        clearScreen();
        displayInstructions();
        displayFleet();
        
        int ch = getch();

        switch (ch) {
            case '1':
                printf("Set speed for Racing Car (0-10): ");
                scanf("%d", &speed);
                setSpeed(0, speed);
                break;
            case '2':
                printf("Set speed for Monster Truck (0-10): ");
                scanf("%d", &speed);
                setSpeed(1, speed);
                break;
            case '3':
                printf("Set speed for Drone (0-10): ");
                scanf("%d", &speed);
                setSpeed(2, speed);
                break;
            case '4':
                printf("Set speed for Speedboat (0-10): ");
                scanf("%d", &speed);
                setSpeed(3, speed);
                break;
            case '5':
                printf("Set speed for Hovercraft (0-10): ");
                scanf("%d", &speed);
                setSpeed(4, speed);
                break;
            case 'm':
                moveVehicles();
                break;
            case 'd':
                displayFleet();
                break;
            case 'q':
                printf("Exiting the simulation...\n");
                exit(0);
            default:
                printf("Invalid command! Please try again.\n");
        }
        
        sleep(1);
    }

    return 0;
}