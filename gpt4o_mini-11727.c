//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_COMMANDS 10
#define MAX_NAME_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    int speed;
    int battery_level;
} Vehicle;

void initialize_vehicle(Vehicle *v, const char *name, int speed) {
    strncpy(v->name, name, MAX_NAME_LENGTH);
    v->speed = speed;
    v->battery_level = 100; // Start with full battery
}

void display_status(Vehicle *v) {
    printf("Vehicle: %s\n", v->name);
    printf("Speed: %d km/h\n", v->speed);
    printf("Battery Level: %d%%\n", v->battery_level);
    printf("------------------------\n");
}

void accelerate(Vehicle *v) {
    if (v->battery_level > 0) {
        v->speed += 10;
        v->battery_level -= 5; // Consuming battery while accelerating
        printf("%s accelerates to %d km/h.\n", v->name, v->speed);
    } else {
        printf("%s has no battery left to accelerate!\n", v->name);
    }
}

void decelerate(Vehicle *v) {
    if (v->speed >= 10) {
        v->speed -= 10;
        printf("%s decelerates to %d km/h.\n", v->name, v->speed);
    } else {
        printf("%s is already at a standstill.\n", v->name);
    }
}

void recharge(Vehicle *v) {
    if (v->battery_level < 100) {
        v->battery_level = 100;
        printf("%s is recharged to full battery.\n", v->name);
    } else {
        printf("%s's battery is already full.\n", v->name);
    }
}

void execute_command(Vehicle *v, const char *command) {
    if (strcmp(command, "status") == 0) {
        display_status(v);
    } else if (strcmp(command, "accelerate") == 0) {
        accelerate(v);
    } else if (strcmp(command, "decelerate") == 0) {
        decelerate(v);
    } else if (strcmp(command, "recharge") == 0) {
        recharge(v);
    } else if (strcmp(command, "exit") == 0) {
        printf("Exiting simulation...\n");
    } else {
        printf("Unknown command: '%s'\n", command);
    }
}

int main() {
    Vehicle my_vehicle;
    char input_command[MAX_COMMANDS];

    initialize_vehicle(&my_vehicle, "RC Racer", 0);
    printf("Welcome to the RC Vehicle Simulation!\n");
    printf("Commands: status, accelerate, decelerate, recharge, exit\n");
    printf("------------------------\n");

    while (1) {
        printf("Enter command: ");
        if (fgets(input_command, sizeof(input_command), stdin) == NULL) {
            perror("Error reading input");
            continue;
        }

        // Remove newline character from the end
        input_command[strcspn(input_command, "\n")] = 0;

        execute_command(&my_vehicle, input_command);
        if (strcmp(input_command, "exit") == 0) {
            break;
        }

        sleep(1); // Slight delay for realism
    }

    return 0;
}