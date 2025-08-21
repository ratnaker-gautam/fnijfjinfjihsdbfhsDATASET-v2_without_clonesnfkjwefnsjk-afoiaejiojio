//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 10
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int isOn;
    int brightness; // 0-100%
} Light;

typedef struct {
    char name[MAX_NAME_LENGTH];
    float temperature; // in Celsius
} Thermostat;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int isArmed; // 0 for disarmed, 1 for armed
} SecuritySystem;

typedef struct {
    Light lights[MAX_DEVICES];
    Thermostat thermostat;
    SecuritySystem security;
    int lightCount;
} SmartHome;

// Function to initialize the SmartHome structure
void initializeSmartHome(SmartHome *home) {
    home->lightCount = 0;
    home->thermostat.temperature = 22.0; // Default temperature
    strcpy(home->security.name, "Front Door");
    home->security.isArmed = 0; // Security is disarmed by default
}

// Function to add a light
void addLight(SmartHome *home, const char *name) {
    if (home->lightCount < MAX_DEVICES) {
        strcpy(home->lights[home->lightCount].name, name);
        home->lights[home->lightCount].isOn = 0; // Light is off
        home->lights[home->lightCount].brightness = 0; // Brightness 0%
        home->lightCount++;
        printf("Light '%s' added successfully.\n", name);
    } else {
        printf("Maximum number of lights reached.\n");
    }
}

// Function to toggle light state
void toggleLight(SmartHome *home, const char *name) {
    for (int i = 0; i < home->lightCount; i++) {
        if (strcmp(home->lights[i].name, name) == 0) {
            home->lights[i].isOn = !home->lights[i].isOn;
            printf("Light '%s' is now %s.\n", name, home->lights[i].isOn ? "ON" : "OFF");
            return;
        }
    }
    printf("Light '%s' not found.\n", name);
}

// Function to set light brightness
void setLightBrightness(SmartHome *home, const char *name, int brightness) {
    if (brightness < 0 || brightness > 100) {
        printf("Brightness must be between 0 and 100.\n");
        return;
    }
    for (int i = 0; i < home->lightCount; i++) {
        if (strcmp(home->lights[i].name, name) == 0) {
            home->lights[i].brightness = brightness;
            printf("Light '%s' brightness set to %d%%.\n", name, brightness);
            return;
        }
    }
    printf("Light '%s' not found.\n", name);
}

// Function to set thermostat temperature
void setTemperature(SmartHome *home, float temperature) {
    home->thermostat.temperature = temperature;
    printf("Thermostat temperature set to %.1f°C.\n", temperature);
}

// Function to arm/disarm security
void toggleSecurity(SmartHome *home) {
    home->security.isArmed = !home->security.isArmed;
    printf("Security system is now %s.\n", home->security.isArmed ? "ARMED" : "DISARMED");
}

// Display the Main Menu
void displayMenu() {
    printf("\nSmart Home Automation System\n");
    printf("1. Add Light\n");
    printf("2. Toggle Light\n");
    printf("3. Set Light Brightness\n");
    printf("4. Set Thermostat Temperature\n");
    printf("5. Toggle Security\n");
    printf("6. Exit\n");
}

int main() {
    SmartHome home;
    initializeSmartHome(&home);
    int choice;
    char name[MAX_NAME_LENGTH];
    int brightness;
    float temperature;

    while (1) {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter light name: ");
                scanf("%s", name);
                addLight(&home, name);
                break;
            case 2:
                printf("Enter light name to toggle: ");
                scanf("%s", name);
                toggleLight(&home, name);
                break;
            case 3:
                printf("Enter light name to set brightness: ");
                scanf("%s", name);
                printf("Enter brightness level (0-100): ");
                scanf("%d", &brightness);
                setLightBrightness(&home, name, brightness);
                break;
            case 4:
                printf("Enter desired temperature: ");
                scanf("%f", &temperature);
                setTemperature(&home, temperature);
                break;
            case 5:
                toggleSecurity(&home);
                break;
            case 6:
                printf("Exiting Smart Home Automation System...\n");
                exit(0);
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    return 0;
}