//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>

// Define the smart home devices
typedef enum {
    LIGHT,
    FAN,
    TV,
    DOOR
} device_type;

typedef struct {
    device_type type;
    char *name;
    int state; // 0 for off, 1 for on
} device;

// Create a list of smart home devices
device devices[] = {
    {LIGHT, "Kitchen Light", 0},
    {FAN, "Living Room Fan", 0},
    {TV, "TV", 0},
    {DOOR, "Front Door", 0}
};

// Define the smart home commands
typedef enum {
    TURN_ON,
    TURN_OFF,
    GET_STATE
} command_type;

typedef struct {
    command_type type;
    device_type device;
} command;

// Function to execute a smart home command
void execute_command(command cmd) {
    switch (cmd.type) {
        case TURN_ON:
            devices[cmd.device].state = 1;
            printf("Turning %s on\n", devices[cmd.device].name);
            break;
        case TURN_OFF:
            devices[cmd.device].state = 0;
            printf("Turning %s off\n", devices[cmd.device].name);
            break;
        case GET_STATE:
            printf("%s is %s\n", devices[cmd.device].name, devices[cmd.device].state ? "on" : "off");
            break;
    }
}

// Main function
int main() {
    // Create a list of smart home commands
    command commands[] = {
        {TURN_ON, LIGHT},
        {TURN_ON, FAN},
        {GET_STATE, TV},
        {TURN_OFF, DOOR}
    };

    // Execute the commands
    for (int i = 0; i < sizeof(commands) / sizeof(command); i++) {
        execute_command(commands[i]);
    }

    return 0;
}