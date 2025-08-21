//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_DISTANCE 100
#define MAX_BATTERY 100

typedef struct {
    int distanceTraveled;
    int batteryLevel;
    char *name;
} RCVehicle;

void initializeVehicle(RCVehicle *vc, const char *name) {
    vc->distanceTraveled = 0;
    vc->batteryLevel = MAX_BATTERY;
    vc->name = strdup(name);
    printf("Initializing the amazing remote-controlled vehicle named '%s'.\n", vc->name);
}

void chargeBattery(RCVehicle *vc) {
    printf("%s's battery was so low it was almost begging for juice!\n", vc->name);
    vc->batteryLevel = MAX_BATTERY;
    printf("Charging complete! Current battery level: %d%%\n", vc->batteryLevel);
}

void moveForward(RCVehicle *vc) {
    if (vc->batteryLevel <= 0) {
        printf("%s tried to move forward but the battery was as dead as a doornail!\n", vc->name);
        return;
    }
    if (vc->distanceTraveled + 10 > MAX_DISTANCE) {
        printf("%s can't move forward! Stuck at the speed limit of %d meters!\n", vc->name, MAX_DISTANCE);
        return;
    }
    vc->distanceTraveled += 10;
    vc->batteryLevel -= 10;
    printf("%s zoomed forward! Current distance: %d meters. Battery: %d%%\n", vc->name, vc->distanceTraveled, vc->batteryLevel);
}

void moveBackward(RCVehicle *vc) {
    if (vc->batteryLevel <= 0) {
        printf("%s's battery is as dry as a desert! No backward movement today!\n", vc->name);
        return;
    }
    if (vc->distanceTraveled <= 0) {
        printf("%s is already at the starting line and can't go backwards even if it wanted to!\n", vc->name);
        return;
    }
    vc->distanceTraveled -= 10;
    vc->batteryLevel -= 10;
    printf("%s moved backward! Current distance: %d meters. Battery: %d%%\n", vc->name, vc->distanceTraveled, vc->batteryLevel);
}

void honkHorn(RCVehicle *vc) {
    printf("%s goes BEEP BEEP! Oh wait, did my batteries just drain a bit more?\n", vc->name);
}

void turnLeft(RCVehicle *vc) {
    if (vc->batteryLevel <= 0) {
        printf("%s tried to turn left but ended up just spinning in place! No energy!\n", vc->name);
        return;
    }
    printf("%s made a spectacular left turn, almost like a dance move! Fancy!\n", vc->name);
    vc->batteryLevel -= 5; // Turning burns a little battery!
    printf("Current Battery: %d%%\n", vc->batteryLevel);
}

void turnRight(RCVehicle *vc) {
    if (vc->batteryLevel <= 0) {
        printf("%s turned right! Oh wait, just in its imagination... No battery!\n", vc->name);
        return;
    }
    printf("%s executed a fancy right turn, looking sharp!\n", vc->name);
    vc->batteryLevel -= 5; // Turning also burns a bit of battery!
    printf("Current Battery: %d%%\n", vc->batteryLevel);
}

void displayStatus(RCVehicle *vc) {
    printf("Status of %s: \n", vc->name);
    printf("Distance Traveled: %d meters\n", vc->distanceTraveled);
    printf("Battery Level: %d%%\n", vc->batteryLevel);
}

void freeVehicle(RCVehicle *vc) {
    free(vc->name);
    printf("Goodbye %s! You will be missed... not really.\n", vc->name);
}

int main() {
    RCVehicle myCar;
    initializeVehicle(&myCar, "Zoomer-9000");

    char command[50];
    while (1) {
        printf("Enter command (forward/backward/left/right/honk/status/charge/exit): ");
        scanf("%s", command);

        if (strcmp(command, "forward") == 0) {
            moveForward(&myCar);
        } else if (strcmp(command, "backward") == 0) {
            moveBackward(&myCar);
        } else if (strcmp(command, "left") == 0) {
            turnLeft(&myCar);
        } else if (strcmp(command, "right") == 0) {
            turnRight(&myCar);
        } else if (strcmp(command, "honk") == 0) {
            honkHorn(&myCar);
        } else if (strcmp(command, "status") == 0) {
            displayStatus(&myCar);
        } else if (strcmp(command, "charge") == 0) {
            chargeBattery(&myCar);
        } else if (strcmp(command, "exit") == 0) {
            break; // Exit the loop
        } else {
            printf("Unknown command! Are you sure you’re not a robot?\n");
        }
        sleep(1);  // Add a little delay for dramatic effect
    }

    freeVehicle(&myCar);
    return 0;
}