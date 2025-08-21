//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: unmistakable
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

// Main control loop flag
bool running = true;

// Device states
bool light_on = false;
bool fan_on = false;
int thermostat_temp = 72;

// Device control functions
void light_toggle() {
    light_on = !light_on;
    printf("Light is now %s\n", light_on ? "on" : "off");
}

void fan_toggle() {
    fan_on = !fan_on;
    printf("Fan is now %s\n", fan_on ? "on" : "off");
}

void thermostat_adjust_temp(int delta) {
    thermostat_temp += delta;
    printf("Thermostat temperature is now %d\n", thermostat_temp);
}

// Command parsing function
void parse_command(const char *cmd) {
    if (strcmp(cmd, "LIGHT_ON") == 0) {
        light_toggle();
    } else if (strcmp(cmd, "LIGHT_OFF") == 0) {
        light_toggle();
    } else if (strcmp(cmd, "FAN_ON") == 0) {
        fan_toggle();
    } else if (strcmp(cmd, "FAN_OFF") == 0) {
        fan_toggle();
    } else if (strcmp(cmd, "THERMOSTAT_UP") == 0) {
        thermostat_adjust_temp(1);
    } else if (strcmp(cmd, "THERMOSTAT_DOWN") == 0) {
        thermostat_adjust_temp(-1);
    } else if (strcmp(cmd, "EXIT") == 0) {
        running = false;
    }
}

// Main control loop
int main() {
    // Print welcome message
    printf("Welcome to the Smart Home Automation System!\n");

    // Main control loop
    while (running) {
        // Get command from user
        char cmd[256];
        fgets(cmd, sizeof(cmd), stdin);

        // Parse command
        parse_command(cmd);
    }

    // Print goodbye message
    printf("Goodbye!\n");

    return 0;
}