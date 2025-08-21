//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LIGHTS 10

typedef enum {
    ON,
    OFF
} LightStatus;

typedef struct {
    char name[20];
    LightStatus status;
} SmartLight;

void turnOnLight(SmartLight *light) {
    light->status = ON;
    printf("🎉 The light '%s' has been turned ON! It's party time! 🎊\n", light->name);
}

void turnOffLight(SmartLight *light) {
    light->status = OFF;
    printf("😢 The light '%s' has been turned OFF! Time to chill... 💤\n", light->name);
}

void toggleLight(SmartLight *light) {
    if (light->status == ON) {
        turnOffLight(light);
    } else {
        turnOnLight(light);
    }
}

void printLightStatus(SmartLight *light) {
    printf("Light Name: %s | Status: %s\n", light->name, light->status == ON ? "ON 💡" : "OFF 🚫");
}

void introduceLight(SmartLight *light, const char *name) {
    strncpy(light->name, name, sizeof(light->name));
    light->status = OFF; // Starts off like a sleepyhead!
    printf("Introducing the new light: '%s'! Its status is OFF, probably snoozing. 😴\n", light->name);
}

void getUserCommand(SmartLight *lights, int count) {
    char command[50];
    printf("Enter a command (e.g. 'turn on <light>', 'turn off <light>', 'status <light>', 'toggle <light>', or 'all status'): ");
    fgets(command, sizeof(command), stdin);
    command[strcspn(command, "\n")] = 0; // Remove the newline character

    if (strcmp(command, "all status") == 0) {
        for (int i = 0; i < count; i++) {
            printLightStatus(&lights[i]);
        }
    } else {
        char action[10], lightName[20];
        sscanf(command, "%s %s", action, lightName);

        for (int i = 0; i < count; i++) {
            if (strcmp(lights[i].name, lightName) == 0) {
                if (strcmp(action, "turn") == 0) {
                    char state[10];
                    sscanf(command + strlen(action) + strlen(lightName) + 2, "%s", state); // Ignore "turn <light> "
                    if (strcmp(state, "on") == 0) {
                        turnOnLight(&lights[i]);
                    } else if (strcmp(state, "off") == 0) {
                        turnOffLight(&lights[i]);
                    }
                } else if (strcmp(action, "status") == 0) {
                    printLightStatus(&lights[i]);
                } else if (strcmp(action, "toggle") == 0) {
                    toggleLight(&lights[i]);
                }
                return;
            }
        }
        printf("💡 Oops! I couldn't find a light named '%s'. Are you sure it's not hiding? 🤔\n", lightName);
    }
}

int main() {
    SmartLight lights[MAX_LIGHTS];
    int lightCount = 0;

    printf("💡 Welcome to the Smart Home Light Control System! 💡\n");

    introduceLight(&lights[lightCount++], "Living Room");
    introduceLight(&lights[lightCount++], "Bedroom");
    introduceLight(&lights[lightCount++], "Kitchen");
    introduceLight(&lights[lightCount++], "Bathroom");

    while (1) {
        getUserCommand(lights, lightCount);

        // Randomly change a light's status every few seconds for entertainment
        if (rand() % 10 < 2) { // 20% chance
            int randomLightIndex = rand() % lightCount;
            toggleLight(&lights[randomLightIndex]);
        }
    }

    return 0;
}