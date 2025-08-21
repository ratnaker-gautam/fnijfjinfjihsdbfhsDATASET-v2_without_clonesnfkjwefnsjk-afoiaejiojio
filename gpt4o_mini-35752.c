//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>

#define MAX_LIGHTS 10
#define NAME_LENGTH 20

typedef struct {
    char name[NAME_LENGTH];
    bool isOn;
    int intensity; // range from 0 to 100
} SmartLight;

void initializeLight(SmartLight *light, const char *name) {
    strncpy(light->name, name, NAME_LENGTH);
    light->isOn = false;
    light->intensity = 0;
}

void toggleLight(SmartLight *light) {
    light->isOn = !light->isOn;
    printf("%s is now %s.\n", light->name, light->isOn ? "ON" : "OFF");
}

void setIntensity(SmartLight *light, int intensity) {
    if (intensity < 0 || intensity > 100) {
        printf("Invalid intensity! Please set a value between 0 and 100.\n");
    } else {
        light->intensity = intensity;
        printf("%s intensity set to %d%%.\n", light->name, intensity);
    }
}

void scheduleLight(SmartLight *light, int hour, int minute, bool turnOn) {
    printf("Scheduling %s to %s at %02d:%02d.\n",
        light->name, turnOn ? "turn on" : "turn off", hour, minute);
        
    // Here we use a simple sleep method for demonstration purposes.
    // In production code, you'd have a more sophisticated scheduling mechanism.
    time_t currentTime = time(NULL);
    struct tm *tm_info = localtime(&currentTime);
    tm_info->tm_hour = hour;
    tm_info->tm_min = minute;
    
    time_t scheduledTime = mktime(tm_info);
    double secondsToWait = difftime(scheduledTime, currentTime);
    
    if (secondsToWait < 0) {
        printf("Scheduled time is in the past. Please set a future time.\n");
        return;
    }

    sleep((unsigned int)secondsToWait);
    if (turnOn) {
        toggleLight(light);
    } else {
        if (light->isOn) {
            toggleLight(light);
        }
    }
}

void printLightStatus(SmartLight *light) {
    printf("Light Name: %s\n", light->name);
    printf("Status: %s\n", light->isOn ? "ON" : "OFF");
    printf("Intensity: %d%%\n", light->intensity);
}

int main() {
    SmartLight lights[MAX_LIGHTS];
    int lightCount = 0;
    
    // Initialize lights
    initializeLight(&lights[lightCount++], "Living Room");
    initializeLight(&lights[lightCount++], "Bedroom");
    initializeLight(&lights[lightCount++], "Kitchen");
    initializeLight(&lights[lightCount++], "Bathroom");
    initializeLight(&lights[lightCount++], "Hallway");

    // User commands
    char command[50];
    while (true) {
        printf("\nEnter command (toggle <light>, set <light> <intensity>, schedule <light> <hour> <minute> <on/off>, status <light>, exit):\n");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // remove newline character
        
        char action[20], lightName[NAME_LENGTH];
        int intensity, hour, minute;
        char onOff[4];
        
        if (sscanf(command, "toggle %s", lightName) == 1) {
            for (int i = 0; i < lightCount; ++i) {
                if (strcmp(lights[i].name, lightName) == 0) {
                    toggleLight(&lights[i]);
                }
            }
        } else if (sscanf(command, "set %s %d", lightName, &intensity) == 2) {
            for (int i = 0; i < lightCount; ++i) {
                if (strcmp(lights[i].name, lightName) == 0) {
                    setIntensity(&lights[i], intensity);
                }
            }
        } else if (sscanf(command, "schedule %s %d %d %s", lightName, &hour, &minute, onOff) == 4) {
            bool turnOn = strcmp(onOff, "on") == 0;
            for (int i = 0; i < lightCount; ++i) {
                if (strcmp(lights[i].name, lightName) == 0) {
                    scheduleLight(&lights[i], hour, minute, turnOn);
                }
            }
        } else if (sscanf(command, "status %s", lightName) == 1) {
            for (int i = 0; i < lightCount; ++i) {
                if (strcmp(lights[i].name, lightName) == 0) {
                    printLightStatus(&lights[i]);
                }
            }
        } else if (strcmp(command, "exit") == 0) {
            break;
        } else {
            printf("Unknown command! Please try again.\n");
        }
    }

    return 0;
}