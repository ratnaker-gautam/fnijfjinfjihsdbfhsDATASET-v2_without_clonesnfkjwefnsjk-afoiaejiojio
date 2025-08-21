//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the states of the smart home devices
enum device_state {
    OFF,
    ON,
    DIMMED
};

// Define the types of smart home devices
enum device_type {
    LIGHT,
    FAN,
    AC,
    TV
};

// Define the structure of a smart home device
struct device {
    char *name;
    enum device_type type;
    enum device_state state;
};

// Create an array of smart home devices
struct device devices[] = {
    { "Living Room Light", LIGHT, OFF },
    { "Bedroom Fan", FAN, OFF },
    { "Master AC", AC, OFF },
    { "Living Room TV", TV, OFF }
};

// Define the commands that can be sent to the smart home devices
enum command {
    TURN_ON,
    TURN_OFF,
    DIM,
    INCREASE_BRIGHTNESS,
    DECREASE_BRIGHTNESS,
    SET_TEMPERATURE,
    INCREASE_TEMPERATURE,
    DECREASE_TEMPERATURE,
    CHANGE_CHANNEL,
    INCREASE_VOLUME,
    DECREASE_VOLUME
};

// Define the function to handle the commands sent to the smart home devices
void handle_command(struct device *device, enum command command) {
    switch (command) {
        case TURN_ON:
            device->state = ON;
            break;
        case TURN_OFF:
            device->state = OFF;
            break;
        case DIM:
            if (device->type == LIGHT) {
                device->state = DIMMED;
            }
            break;
        case INCREASE_BRIGHTNESS:
            if (device->type == LIGHT && device->state == DIMMED) {
                device->state = ON;
            }
            break;
        case DECREASE_BRIGHTNESS:
            if (device->type == LIGHT && device->state == ON) {
                device->state = DIMMED;
            }
            break;
        case SET_TEMPERATURE:
            if (device->type == AC) {
                // Get the desired temperature from the user
                int temperature;
                printf("Enter the desired temperature: ");
                scanf("%d", &temperature);

                // Set the AC temperature to the desired temperature
                device->state = temperature;
            }
            break;
        case INCREASE_TEMPERATURE:
            if (device->type == AC) {
                // Increase the AC temperature by 1 degree Celsius
                device->state++;
            }
            break;
        case DECREASE_TEMPERATURE:
            if (device->type == AC) {
                // Decrease the AC temperature by 1 degree Celsius
                device->state--;
            }
            break;
        case CHANGE_CHANNEL:
            if (device->type == TV) {
                // Get the desired channel from the user
                int channel;
                printf("Enter the desired channel: ");
                scanf("%d", &channel);

                // Change the TV channel to the desired channel
                device->state = channel;
            }
            break;
        case INCREASE_VOLUME:
            if (device->type == TV) {
                // Increase the TV volume by 1 unit
                device->state++;
            }
            break;
        case DECREASE_VOLUME:
            if (device->type == TV) {
                // Decrease the TV volume by 1 unit
                device->state--;
            }
            break;
    }
}

// Define the function to print the status of the smart home devices
void print_status() {
    for (int i = 0; i < 4; i++) {
        printf("%s: ", devices[i].name);

        switch (devices[i].state) {
            case OFF:
                printf("Off\n");
                break;
            case ON:
                printf("On\n");
                break;
            case DIMMED:
                printf("Dimmed\n");
                break;
        }
    }
}

// Define the main function
int main() {
    // Get the command from the user
    enum command command;
    printf("Enter the command: ");
    scanf("%d", &command);

    // Get the device name from the user
    char device_name[50];
    printf("Enter the device name: ");
    scanf("%s", device_name);

    // Find the device by name
    struct device *device = NULL;
    for (int i = 0; i < 4; i++) {
        if (strcmp(devices[i].name, device_name) == 0) {
            device = &devices[i];
            break;
        }
    }

    // If the device is not found, print an error message
    if (device == NULL) {
        printf("Device not found!\n");
        return 1;
    }

    // Handle the command
    handle_command(device, command);

    // Print the status of the smart home devices
    print_status();

    return 0;
}