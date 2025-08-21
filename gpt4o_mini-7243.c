//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[20];
    float altitude;
    float positionX;
    float positionY;
} Drone;

void initializeDrone(Drone *drone, const char* name) {
    strcpy(drone->name, name);
    drone->altitude = 0.0f;
    drone->positionX = 0.0f;
    drone->positionY = 0.0f;
}

void ascend(Drone *drone) {
    drone->altitude += 1.0f;
    printf("%s, ascends towards the heavens, reaching an altitude of %.2f meters.\n", drone->name, drone->altitude);
}

void descend(Drone *drone) {
    if (drone->altitude > 0) {
        drone->altitude -= 1.0f;
        printf("%s, lowers its gaze, descending with grace to an altitude of %.2f meters.\n", drone->name, drone->altitude);
    } else {
        printf("%s, is already on the ground, no further descent possible.\n", drone->name);
    }
}

void moveLeft(Drone *drone) {
    drone->positionX -= 1.0f;
    printf("%s, drifts left as love does, moving to position (%.2f, %.2f).\n", drone->name, drone->positionX, drone->positionY);
}

void moveRight(Drone *drone) {
    drone->positionX += 1.0f;
    printf("%s, glides right as the stars align, moving to position (%.2f, %.2f).\n", drone->name, drone->positionX, drone->positionY);
}

void moveForward(Drone *drone) {
    drone->positionY += 1.0f;
    printf("%s, dashes forward into the unknown, to position (%.2f, %.2f).\n", drone->name, drone->positionX, drone->positionY);
}

void moveBackward(Drone *drone) {
    drone->positionY -= 1.0f;
    printf("%s, retreats softly as love's trials grow, moving to position (%.2f, %.2f).\n", drone->name, drone->positionX, drone->positionY);
}

void droneStatus(const Drone *drone) {
    printf("Behold! %s hovers at altitude of %.2f meters, at position (%.2f, %.2f).\n",
           drone->name, drone->altitude, drone->positionX, drone->positionY);
}

int main() {
    Drone romeo;
    Drone juliet;
    initializeDrone(&romeo, "Romeo");
    initializeDrone(&juliet, "Juliet");

    char command[20];
    
    printf("Alas! A remote control to steer the hearts of the skies!\n");
    printf("Commands: ascend, descend, moveLeft, moveRight, moveForward, moveBackward, status, exit\n");

    while (1) {
        printf("\nEnter command for Romeo: ");
        scanf("%s", command);

        if (strcmp(command, "exit") == 0) {
            break;
        } else if (strcmp(command, "ascend") == 0) {
            ascend(&romeo);
        } else if (strcmp(command, "descend") == 0) {
            descend(&romeo);
        } else if (strcmp(command, "moveLeft") == 0) {
            moveLeft(&romeo);
        } else if (strcmp(command, "moveRight") == 0) {
            moveRight(&romeo);
        } else if (strcmp(command, "moveForward") == 0) {
            moveForward(&romeo);
        } else if (strcmp(command, "moveBackward") == 0) {
            moveBackward(&romeo);
        } else if (strcmp(command, "status") == 0) {
            droneStatus(&romeo);
        } else {
            printf("Alas! Invalid command!\n");
        }

        printf("\nEnter command for Juliet: ");
        scanf("%s", command);

        if (strcmp(command, "exit") == 0) {
            break;
        } else if (strcmp(command, "ascend") == 0) {
            ascend(&juliet);
        } else if (strcmp(command, "descend") == 0) {
            descend(&juliet);
        } else if (strcmp(command, "moveLeft") == 0) {
            moveLeft(&juliet);
        } else if (strcmp(command, "moveRight") == 0) {
            moveRight(&juliet);
        } else if (strcmp(command, "moveForward") == 0) {
            moveForward(&juliet);
        } else if (strcmp(command, "moveBackward") == 0) {
            moveBackward(&juliet);
        } else if (strcmp(command, "status") == 0) {
            droneStatus(&juliet);
        } else {
            printf("Alas! Invalid command!\n");
        }
    }

    printf("The stars shall guide you, Romeo and Juliet, as you take your final flight!\n");
    return 0;
}