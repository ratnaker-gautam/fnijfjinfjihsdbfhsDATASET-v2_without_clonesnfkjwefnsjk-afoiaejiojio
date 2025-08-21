//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    int lights;       // 0 for OFF, 1 for ON
    int thermostat;   // Temperature setting in °C
    int security;     // 0 for OFF, 1 for ON
} SmartHome;

void displayStatus(SmartHome home) {
    printf("\nSmart Home Status:\n");
    printf("  Lights: %s\n", home.lights ? "ON" : "OFF");
    printf("  Thermostat: %d °C\n", home.thermostat);
    printf("  Security System: %s\n", home.security ? "ARMED" : "DISARMED");
}

void changeLights(SmartHome *home, const char *action) {
    if (strcmp(action, "on") == 0) {
        home->lights = 1;
        printf("Lights turned ON.\n");
    } else if (strcmp(action, "off") == 0) {
        home->lights = 0;
        printf("Lights turned OFF.\n");
    } else {
        printf("Invalid action for lights.\n");
    }
}

void setThermostat(SmartHome *home, int temperature) {
    home->thermostat = temperature;
    printf("Thermostat set to %d °C.\n", temperature);
}

void toggleSecurity(SmartHome *home) {
    home->security = !home->security;
    printf("Security System %s.\n", home->security ? "ARMED" : "DISARMED");
}

void weatherAdaptation(SmartHome *home) {
    // Simulate changing environmental conditions
    srand(time(0));
    int weather_condition = rand() % 3; // 0: Sunny, 1: Rainy, 2: Cold

    switch (weather_condition) {
    case 0: // Sunny
        printf("It's a sunny day!\n");
        changeLights(home, "off");
        setThermostat(home, 22); // Comfortable temperature
        break;
    case 1: // Rainy
        printf("It's rainy outside!\n");
        changeLights(home, "on");
        setThermostat(home, 21);
        break;
    case 2: // Cold
        printf("It's cold outside!\n");
        changeLights(home, "off");
        setThermostat(home, 24); // Warmer temperature
        break;
    }
}

int main() {
    SmartHome home = {0, 20, 0}; // Initial state: lights off, thermostat at 20°C, security off
    char command[50];
    
    printf("Welcome to Smart Home Automation System.\n");
    
    while (1) {
        displayStatus(home);
        printf("\nEnter a command (light on/off, set temp <number>, toggle security, exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "exit") == 0) {
            printf("Exiting Smart Home Automation.\n");
            break;
        } else if (strncmp(command, "light", 5) == 0) {
            char *action = command + 6; // Get action (on/off)
            changeLights(&home, action);
        } else if (strncmp(command, "set temp", 8) == 0) {
            int temperature = atoi(command + 9); // Get temperature after the command
            if (temperature >= 16 && temperature <= 30) { // Reasonable temperature range
                setThermostat(&home, temperature);
            } else {
                printf("Invalid temperature setting.\n");
            }
        } else if (strcmp(command, "toggle security") == 0) {
            toggleSecurity(&home);
        } else {
            printf("Invalid command.\n");
        }

        weatherAdaptation(&home); // Adapt settings based on simulated weather
    }

    return 0;
}