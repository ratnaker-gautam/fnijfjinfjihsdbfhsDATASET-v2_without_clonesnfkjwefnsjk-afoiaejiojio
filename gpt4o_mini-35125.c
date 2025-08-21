//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: introspective
#include <stdio.h>
#include <string.h>

#define MAX_LIGHTS 10

typedef struct {
    char name[20];
    int isOn;
    int brightness; // Range from 0 to 100
    char color[20];
} SmartLight;

SmartLight lights[MAX_LIGHTS];
int lightCount = 0;

void initializeLights() {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        snprintf(lights[i].name, sizeof(lights[i].name), "Light %d", i + 1);
        lights[i].isOn = 0; // off by default
        lights[i].brightness = 0;
        snprintf(lights[i].color, sizeof(lights[i].color), "White");
    }
    lightCount = MAX_LIGHTS;
}

void turnOnLight(int index) {
    if (index >= 0 && index < lightCount) {
        lights[index].isOn = 1;
        printf("%s is turned ON.\n", lights[index].name);
    } else {
        printf("Invalid light index!\n");
    }
}

void turnOffLight(int index) {
    if (index >= 0 && index < lightCount) {
        lights[index].isOn = 0;
        printf("%s is turned OFF.\n", lights[index].name);
    } else {
        printf("Invalid light index!\n");
    }
}

void setBrightness(int index, int brightness) {
    if (index >= 0 && index < lightCount) {
        if (brightness >= 0 && brightness <= 100) {
            lights[index].brightness = brightness;
            printf("Brightness of %s set to %d%%.\n", lights[index].name, brightness);
        } else {
            printf("Brightness must be between 0 and 100.\n");
        }
    } else {
        printf("Invalid light index!\n");
    }
}

void changeColor(int index, const char* color) {
    if (index >= 0 && index < lightCount) {
        strncpy(lights[index].color, color, sizeof(lights[index].color));
        printf("Color of %s changed to %s.\n", lights[index].name, lights[index].color);
    } else {
        printf("Invalid light index!\n");
    }
}

void displayLightStatus() {
    printf("Current Light Status:\n");
    for (int i = 0; i < lightCount; i++) {
        printf("%s: %s, Brightness: %d%%, Color: %s\n", 
               lights[i].name, 
               lights[i].isOn ? "ON" : "OFF", 
               lights[i].brightness, 
               lights[i].color);
    }
}

int main() {
    initializeLights();
    char command[50];
    int lightIndex, brightness;
    char color[20];

    while (1) {
        printf("Enter command (ON, OFF, BRIGHTNESS, COLOR, STATUS, EXIT): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove trailing newline

        if (strcmp(command, "EXIT") == 0) {
            break;
        } else if (strcmp(command, "STATUS") == 0) {
            displayLightStatus();
        } else {
            printf("Enter light index (1-%d): ", lightCount);
            scanf("%d", &lightIndex);
            lightIndex--; // Convert to zero-based index

            if (strcmp(command, "ON") == 0) {
                turnOnLight(lightIndex);
            } else if (strcmp(command, "OFF") == 0) {
                turnOffLight(lightIndex);
            } else if (strcmp(command, "BRIGHTNESS") == 0) {
                printf("Enter brightness (0-100): ");
                scanf("%d", &brightness);
                setBrightness(lightIndex, brightness);
            } else if (strcmp(command, "COLOR") == 0) {
                printf("Enter color: ");
                scanf("%s", color);
                changeColor(lightIndex, color);
            } else {
                printf("Unknown command!\n");
            }
        }
        while (getchar() != '\n'); // Clear input buffer
    }
    
    return 0;
}