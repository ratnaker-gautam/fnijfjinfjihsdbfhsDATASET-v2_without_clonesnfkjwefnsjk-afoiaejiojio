//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: calm
#include <stdio.h>
#include <stdbool.h>

bool running = true;
int current_floor = 0;

void enter(int floor) {
    if (floor < current_floor || floor > 12) {
        printf("Invalid floor number.\n");
        return;
    }
    current_floor = floor;
}

void exit() {
    if (current_floor == 0) {
        printf("Cannot exit from the ground floor.\n");
        return;
    }
    current_floor--;
}

void check_floor() {
    printf("Current floor: %d\n", current_floor);
}

int main() {
    do {
        printf("Enter command (enter, exit, check, quit): ");
        char cmd[100];
        fgets(cmd, sizeof(cmd), stdin);
        cmd[strcspn(cmd, "\n")] = '\0';

        if (strcmp(cmd, "enter") == 0) {
            int floor;
            printf("Enter floor number: ");
            fflush(stdin);
            scanf("%d", &floor);
            enter(floor);
        } else if (strcmp(cmd, "exit") == 0) {
            exit();
        } else if (strcmp(cmd, "check") == 0) {
            check_floor();
        } else if (strcmp(cmd, "quit") == 0) {
            running = false;
        } else {
            printf("Invalid command.\n");
        }
    } while (running);

    return 0;
}