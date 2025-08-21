//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// Structure to represent the Drone
typedef struct {
    char name[20];
    int altitude;
} Drone;

// Function to initialize the Drone
void summon_drone(Drone *d, const char *name) {
    strcpy(d->name, name);
    d->altitude = 0;
    printf("Behold! The drone of %s hath appeared from the mists!\n", d->name);
}

// Function to make the Drone ascend
void ascend(Drone *d, int height) {
    d->altitude += height;
    printf("%s ascends to a height of %d feet!\n", d->name, d->altitude);
}

// Function to make the Drone descend
void descend(Drone *d, int height) {
    if (d->altitude >= height) {
        d->altitude -= height;
        printf("%s descends gracefully to a height of %d feet!\n", d->name, d->altitude);
    } else {
        printf("%s cannot descend further! Currently at a height of %d feet.\n", d->name, d->altitude);
    }
}

// Function to move the Drone left
void move_left(Drone *d) {
    printf("%s doth fly to the left!\n", d->name);
}

// Function to move the Drone right
void move_right(Drone *d) {
    printf("%s doth soar to the right!\n", d->name);
}

// Function to make the Drone hover
void hover(Drone *d) {
    printf("%s hovers majestically in the sky at a height of %d feet!\n", d->name, d->altitude);
}

// Function to land the Drone
void land(Drone *d) {
    d->altitude = 0;
    printf("%s hath safely landed upon the ground!\n", d->name);
}

// Main function to command the Drone
int main() {
    Drone my_drone;
    char command[50];
    
    summon_drone(&my_drone, "Sir Dronington");

    printf("Enter the command for Sir Dronington (ascend, descend, left, right, hover, land, exit):\n");
    
    while (1) {
        printf("> ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "ascend") == 0) {
            ascend(&my_drone, 10);
        } else if (strcmp(command, "descend") == 0) {
            descend(&my_drone, 10);
        } else if (strcmp(command, "left") == 0) {
            move_left(&my_drone);
        } else if (strcmp(command, "right") == 0) {
            move_right(&my_drone);
        } else if (strcmp(command, "hover") == 0) {
            hover(&my_drone);
        } else if (strcmp(command, "land") == 0) {
            land(&my_drone);
        } else if (strcmp(command, "exit") == 0) {
            printf("Farewell! Until we meet again!\n");
            break;
        } else {
            printf("Alas! The command is unknown to this magical drone!\n");
        }

        sleep(1); // Waiting period to simulate drone action time
    }

    return 0;
}