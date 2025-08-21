//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the smart home devices
typedef enum {
    LIGHT,
    FAN,
    AC,
    TV
} device_type;

typedef struct {
    device_type type;
    char *name;
    int state; // 0 for off, 1 for on
} device;

// Create an array of smart home devices
device devices[] = {
    {LIGHT, "Living Room Light", 0},
    {FAN, "Bedroom Fan", 0},
    {AC, "Kitchen AC", 0},
    {TV, "Living Room TV", 0}
};

// Define the smart home commands
typedef enum {
    TURN_ON,
    TURN_OFF,
    GET_STATUS
} command;

typedef struct {
    command cmd;
    device_type type;
    char *name;
} command_request;

// Process a smart home command
void process_command(command_request *request) {
    // Find the device in the array
    for (int i = 0; i < sizeof(devices) / sizeof(device); i++) {
        if (devices[i].type == request->type && strcmp(devices[i].name, request->name) == 0) {
            // Perform the command
            switch (request->cmd) {
                case TURN_ON:
                    devices[i].state = 1;
                    printf("%s turned on.\n", devices[i].name);
                    break;
                case TURN_OFF:
                    devices[i].state = 0;
                    printf("%s turned off.\n", devices[i].name);
                    break;
                case GET_STATUS:
                    printf("%s is %s.\n", devices[i].name, devices[i].state ? "on" : "off");
                    break;
            }
            break;
        }
    }
}

// Generate a random smart home command
command_request generate_random_command() {
    command_request request;
    request.cmd = rand() % 3;
    request.type = rand() % 4;
    request.name = devices[request.type].name;
    return request;
}

// Main function
int main() {
    srand(time(NULL));

    // Generate and process 10 random smart home commands
    for (int i = 0; i < 10; i++) {
        command_request request = generate_random_command();
        process_command(&request);
    }

    return 0;
}