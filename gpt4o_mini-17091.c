//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int lights;       // 1 for ON, 0 for OFF
    int thermostat;   // in degrees Celsius
    int security;     // 1 for armed, 0 for disarmed
} SmartHome;

void toggleLights(SmartHome *home) {
    home->lights = !home->lights;
    printf("Lights are now %s.\n", home->lights ? "ON" : "OFF");
}

void setThermostat(SmartHome *home, int temp) {
    if (temp < 10 || temp > 30) {
        printf("Please set the temperature between 10 and 30 degrees Celsius.\n");
    } else {
        home->thermostat = temp;
        printf("Thermostat set to %d degrees Celsius.\n", home->thermostat);
    }
}

void toggleSecurity(SmartHome *home) {
    home->security = !home->security;
    printf("Security system is now %s.\n", home->security ? "ARMED" : "DISARMED");
}

void displayStatus(const SmartHome *home) {
    printf("\n--- Current Smart Home Status ---\n");
    printf("Lights: %s\n", home->lights ? "ON" : "OFF");
    printf("Thermostat: %d°C\n", home->thermostat);
    printf("Security: %s\n", home->security ? "ARMED" : "DISARMED");
    printf("----------------------------------\n");
}

int main() {
    SmartHome myHome = {0, 20, 0}; // Initializing smart home devices
    char command[50];
    
    printf("Welcome to your Smart Home Automation System!\n");
    printf("You can control your home with the following commands:\n");
    printf("1. toggle lights\n");
    printf("2. set temperature <value>\n");
    printf("3. toggle security\n");
    printf("4. status\n");
    printf("5. exit\n");
    
    while (1) {
        printf("\nEnter a command: ");
        fgets(command, sizeof(command), stdin);
        
        // Remove newline character from input
        command[strcspn(command, "\n")] = 0;

        if (strcmp(command, "toggle lights") == 0) {
            toggleLights(&myHome);
        } 
        else if (strncmp(command, "set temperature", 16) == 0) {
            int temp = atoi(command + 17); // extract temperature value
            setThermostat(&myHome, temp);
        } 
        else if (strcmp(command, "toggle security") == 0) {
            toggleSecurity(&myHome);
        } 
        else if (strcmp(command, "status") == 0) {
            displayStatus(&myHome);
        } 
        else if (strcmp(command, "exit") == 0) {
            printf("Exiting Smart Home Automation. Goodbye!\n");
            break;        
        } 
        else {
            printf("Unknown command! Please try again.\n");
        }
    }
    
    return 0;
}