//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int main() {

    char drone_command[50];
    char drone_response[100];
    int drone_status = 0;

    printf("Drone Remote Control\n");
    printf("Enter commands to control the drone.\n");

    while(1) {
        printf("Enter command: ");
        fgets(drone_command, 50, stdin);
        drone_command[strcspn(drone_command, "\n")] = '\0';

        // Check if command is valid
        if(strcmp(drone_command, "takeoff") == 0) {
            drone_status = 1;
            printf("Drone taking off...\n");
        } else if(strcmp(drone_command, "land") == 0) {
            drone_status = 0;
            printf("Drone landing...\n");
        } else if(strcmp(drone_command, "move") == 0) {
            printf("Enter direction: ");
            fgets(drone_command, 50, stdin);
            drone_command[strcspn(drone_command, "\n")] = '\0';

            if(strcmp(drone_command, "forward") == 0) {
                printf("Drone moving forward...\n");
            } else if(strcmp(drone_command, "backward") == 0) {
                printf("Drone moving backward...\n");
            } else if(strcmp(drone_command, "left") == 0) {
                printf("Drone moving left...\n");
            } else if(strcmp(drone_command, "right") == 0) {
                printf("Drone moving right...\n");
            }
        } else if(strcmp(drone_command, "status") == 0) {
            if(drone_status == 1) {
                printf("Drone is in the air.\n");
            } else {
                printf("Drone is on the ground.\n");
            }
        } else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}