//Falcon2-11B DATASET v1.0 Category: Drone Remote Control ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <math.h>

typedef struct {
    double x;
    double y;
    double z;
    double w;
} quaternion;

typedef struct {
    double roll;
    double pitch;
    double yaw;
    double throttle;
} command;

command parse_command(char* command_string) {
    command command_struct;
    char* command_tokens[4];
    char* token;
    char* token_ptr;
    int i;

    token_ptr = strtok(command_string, " ");
    command_struct.roll = atof(token_ptr);
    token_ptr = strtok(NULL, " ");
    command_struct.pitch = atof(token_ptr);
    token_ptr = strtok(NULL, " ");
    command_struct.yaw = atof(token_ptr);
    token_ptr = strtok(NULL, " ");
    command_struct.throttle = atof(token_ptr);

    return command_struct;
}

void print_command(command command_struct) {
    printf("Roll: %f\n", command_struct.roll);
    printf("Pitch: %f\n", command_struct.pitch);
    printf("Yaw: %f\n", command_struct.yaw);
    printf("Throttle: %f\n", command_struct.throttle);
}

int main(int argc, char* argv[]) {
    char command_string[256];
    command command_struct;

    while (1) {
        printf("Enter command (e.g., 'forward 0.5 0 0 1'): ");
        fgets(command_string, sizeof(command_string), stdin);
        command_struct = parse_command(command_string);
        print_command(command_struct);

        if (strcmp(command_string, "exit") == 0) {
            break;
        }
    }

    return 0;
}