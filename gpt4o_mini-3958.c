//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 50
#define MAX_NAME_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    float altitude; // in meters
    float speed;    // in meters per second
} Drone;

void initializeDrone(Drone *drone, const char *name) {
    strncpy(drone->name, name, MAX_NAME_LENGTH);
    drone->altitude = 0.0;
    drone->speed = 0.0;
    printf("%s initialized. Ready to fly!\n", drone->name);
}

void takeOff(Drone *drone) {
    if (drone->altitude == 0) {
        drone->altitude = 5.0; // take off to 5 meters
        printf("%s has taken off to an altitude of %.2f meters.\n", drone->name, drone->altitude);
    } else {
        printf("%s is already in the air at an altitude of %.2f meters.\n", drone->name, drone->altitude);
    }
}

void land(Drone *drone) {
    if (drone->altitude > 0) {
        drone->altitude = 0.0; // land
        printf("%s has landed safely.\n", drone->name);
    } else {
        printf("%s is already on the ground.\n", drone->name);
    }
}

void increaseAltitude(Drone *drone, float increment) {
    drone->altitude += increment;
    printf("%s ascended. Current altitude: %.2f meters.\n", drone->name, drone->altitude);
}

void decreaseAltitude(Drone *drone, float decrement) {
    if (drone->altitude <= decrement) {
        drone->altitude = 0.0; // can't go below ground
        printf("%s has landed safely as altitude can’t go negative.\n", drone->name);
    } else {
        drone->altitude -= decrement;
        printf("%s descended. Current altitude: %.2f meters.\n", drone->name, drone->altitude);
    }
}

void increaseSpeed(Drone *drone, float increment) {
    drone->speed += increment;
    printf("%s increased speed to %.2f m/s.\n", drone->name, drone->speed);
}

void decreaseSpeed(Drone *drone, float decrement) {
    if (drone->speed <= decrement) {
        drone->speed = 0.0; // can't go below zero speed
        printf("%s has stopped.\n", drone->name);
    } else {
        drone->speed -= decrement;
        printf("%s decreased speed to %.2f m/s.\n", drone->name, drone->speed);
    }
}

void displayStatus(Drone *drone) {
    printf("Current status of %s:\n", drone->name);
    printf("Altitude: %.2f meters\n", drone->altitude);
    printf("Speed: %.2f m/s\n", drone->speed);
}

void showMenu() {
    printf("\nDrone Remote Control Menu:\n");
    printf("1. Take Off\n");
    printf("2. Land\n");
    printf("3. Increase Altitude\n");
    printf("4. Decrease Altitude\n");
    printf("5. Increase Speed\n");
    printf("6. Decrease Speed\n");
    printf("7. Display Status\n");
    printf("8. Exit\n");
    printf("Choose an option: ");
}

int main() {
    char droneName[MAX_NAME_LENGTH];
    printf("Enter Drone Name: ");
    fgets(droneName, MAX_NAME_LENGTH, stdin);
    droneName[strcspn(droneName, "\n")] = '\0'; // remove trailing newline
    
    Drone myDrone;
    initializeDrone(&myDrone, droneName);

    int choice;
    float value;

    while (1) {
        showMenu();
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                takeOff(&myDrone);
                break;
            case 2:
                land(&myDrone);
                break;
            case 3:
                printf("Increase altitude by (meters): ");
                scanf("%f", &value);
                increaseAltitude(&myDrone, value);
                break;
            case 4:
                printf("Decrease altitude by (meters): ");
                scanf("%f", &value);
                decreaseAltitude(&myDrone, value);
                break;
            case 5:
                printf("Increase speed by (m/s): ");
                scanf("%f", &value);
                increaseSpeed(&myDrone, value);
                break;
            case 6:
                printf("Decrease speed by (m/s): ");
                scanf("%f", &value);
                decreaseSpeed(&myDrone, value);
                break;
            case 7:
                displayStatus(&myDrone);
                break;
            case 8:
                printf("Exiting drone control.\n");
                exit(0);
            default:
                printf("Invalid option. Please try again.\n");
        }
        sleep(1); // Delay for better readability of outputs
    }
    return 0;
}