//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_COMMAND_LEN 100
#define MAX_DRONES 10

typedef struct {
    int id;
    char name[50];
    float altitude;
    float speed;
    int isFlying;
} Drone;

Drone drones[MAX_DRONES];
int drone_count = 0;

void add_drone(const char *name) {
    if (drone_count >= MAX_DRONES) {
        printf("Max drone limit reached!\n");
        return;
    }
    drones[drone_count].id = drone_count + 1;
    strcpy(drones[drone_count].name, name);
    drones[drone_count].altitude = 0.0f;
    drones[drone_count].speed = 0.0f;
    drones[drone_count].isFlying = 0; // Not flying initially
    drone_count++;
    printf("Drone '%s' added with ID %d.\n", name, drones[drone_count - 1].id);
}

void take_off(int id) {
    if (id < 1 || id > drone_count) {
        printf("Invalid Drone ID!\n");
        return;
    }
    Drone *drone = &drones[id - 1];
    if (drone->isFlying) {
        printf("Drone '%s' is already flying.\n", drone->name);
        return;
    }
    drone->altitude = 10.0f; // Take-off to a height of 10 meters
    drone->speed = 5.0f;      // Flying speed
    drone->isFlying = 1;      // Now flying
    printf("Drone '%s' has taken off!\n", drone->name);
}

void land(int id) {
    if (id < 1 || id > drone_count) {
        printf("Invalid Drone ID!\n");
        return;
    }
    Drone *drone = &drones[id - 1];
    if (!drone->isFlying) {
        printf("Drone '%s' is already on the ground.\n", drone->name);
        return;
    }
    drone->altitude = 0.0f;
    drone->isFlying = 0; // Now on the ground
    printf("Drone '%s' has landed safely.\n", drone->name);
}

void adjust_speed(int id, float new_speed) {
    if (id < 1 || id > drone_count) {
        printf("Invalid Drone ID!\n");
        return;
    }
    Drone *drone = &drones[id - 1];
    if (!drone->isFlying) {
        printf("Drone '%s' is not flying, speed cannot be adjusted.\n", drone->name);
        return;
    }
    drone->speed = new_speed;
    printf("Drone '%s' speed adjusted to %.2f m/s.\n", drone->name, new_speed);
}

void display_drone_status(int id) {
    if (id < 1 || id > drone_count) {
        printf("Invalid Drone ID!\n");
        return;
    }
    Drone *drone = &drones[id - 1];
    printf("Drone ID: %d\n", drone->id);
    printf("Name: %s\n", drone->name);
    printf("Altitude: %.2f m\n", drone->altitude);
    printf("Speed: %.2f m/s\n", drone->speed);
    printf("Status: %s\n", drone->isFlying ? "Flying" : "On the ground");
}

void list_drones() {
    if (drone_count == 0) {
        printf("No drones available!\n");
        return;
    }
    printf("Currently available drones:\n");
    for (int i = 0; i < drone_count; i++) {
        printf("ID: %d, Name: %s\n", drones[i].id, drones[i].name);
    }
}

int main() {
    char command[MAX_COMMAND_LEN];
    char drone_name[50];
    int id;
    float speed;

    while (1) {
        printf("Enter command (add, takeoff, land, speed, status, list, exit): ");
        fgets(command, MAX_COMMAND_LEN, stdin);
        command[strcspn(command, "\n")] = '\0'; // Remove trailing newline

        if (strcmp(command, "exit") == 0) {
            printf("Exiting the program.\n");
            break;
        } else if (strcmp(command, "list") == 0) {
            list_drones();
        } else if (strcmp(command, "add") == 0) {
            printf("Enter drone name: ");
            fgets(drone_name, 50, stdin);
            drone_name[strcspn(drone_name, "\n")] = '\0'; // Remove trailing newline
            add_drone(drone_name);
        } else if (strcmp(command, "takeoff") == 0) {
            printf("Enter drone ID to take off: ");
            scanf("%d", &id);
            take_off(id);
            while (getchar() != '\n'); // Clear input buffer
        } else if (strcmp(command, "land") == 0) {
            printf("Enter drone ID to land: ");
            scanf("%d", &id);
            land(id);
            while (getchar() != '\n'); // Clear input buffer
        } else if (strcmp(command, "speed") == 0) {
            printf("Enter drone ID to adjust speed: ");
            scanf("%d", &id);
            printf("Enter new speed: ");
            scanf("%f", &speed);
            adjust_speed(id, speed);
            while (getchar() != '\n'); // Clear input buffer
        } else if (strcmp(command, "status") == 0) {
            printf("Enter drone ID to view status: ");
            scanf("%d", &id);
            display_drone_status(id);
            while (getchar() != '\n'); // Clear input buffer
        } else {
            printf("Unrecognized command: %s\n", command);
        }
    }
    return 0;
}