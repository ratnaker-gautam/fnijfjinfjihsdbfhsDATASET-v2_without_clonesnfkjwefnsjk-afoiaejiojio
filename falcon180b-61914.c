//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

#define DRONE_COMMAND_TAKEOFF 1
#define DRONE_COMMAND_LAND 2
#define DRONE_COMMAND_FORWARD 3
#define DRONE_COMMAND_BACKWARD 4
#define DRONE_COMMAND_LEFT 5
#define DRONE_COMMAND_RIGHT 6
#define DRONE_COMMAND_UP 7
#define DRONE_COMMAND_DOWN 8

typedef struct {
    int16_t roll;
    int16_t pitch;
    int16_t yaw;
    int16_t throttle;
} drone_control_t;

void drone_send_command(int32_t command) {
    printf("Sending command: %d\n", command);
}

int32_t drone_parse_command(const char* command_string) {
    if (strcmp(command_string, "takeoff") == 0) {
        return DRONE_COMMAND_TAKEOFF;
    } else if (strcmp(command_string, "land") == 0) {
        return DRONE_COMMAND_LAND;
    } else if (strcmp(command_string, "forward") == 0) {
        return DRONE_COMMAND_FORWARD;
    } else if (strcmp(command_string, "backward") == 0) {
        return DRONE_COMMAND_BACKWARD;
    } else if (strcmp(command_string, "left") == 0) {
        return DRONE_COMMAND_LEFT;
    } else if (strcmp(command_string, "right") == 0) {
        return DRONE_COMMAND_RIGHT;
    } else if (strcmp(command_string, "up") == 0) {
        return DRONE_COMMAND_UP;
    } else if (strcmp(command_string, "down") == 0) {
        return DRONE_COMMAND_DOWN;
    } else {
        return -1;
    }
}

int main() {
    char command_buffer[64];
    while (true) {
        printf("Enter command: ");
        fgets(command_buffer, sizeof(command_buffer), stdin);
        int32_t command = drone_parse_command(command_buffer);
        if (command!= -1) {
            drone_send_command(command);
        }
    }
    return 0;
}