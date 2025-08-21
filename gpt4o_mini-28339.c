//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_LIGHTS 10
#define NAME_LENGTH 20

typedef struct {
    char name[NAME_LENGTH];
    int brightness; // 0 to 100
    int is_on;      // 1 for ON, 0 for OFF
} SmartLight;

SmartLight lights[MAX_LIGHTS];
int num_of_lights;

void initializeLights() {
    num_of_lights = 0;
    for (int i = 0; i < MAX_LIGHTS; i++) {
        snprintf(lights[i].name, NAME_LENGTH, "Light %d", i + 1);
        lights[i].brightness = 0;
        lights[i].is_on = 0;
    }
}

void addLight(char *name) {
    if (num_of_lights < MAX_LIGHTS) {
        strncpy(lights[num_of_lights].name, name, NAME_LENGTH - 1);
        lights[num_of_lights].brightness = 0;
        lights[num_of_lights].is_on = 0;
        num_of_lights++;
        printf("Added %s to the smart home system.\n", name);
    } else {
        printf("Max limit of lights reached!\n");
    }
}

void turnOnLight(int index) {
    if (index >= 0 && index < num_of_lights) {
        lights[index].is_on = 1;
        printf("%s is now ON.\n", lights[index].name);
    } else {
        printf("Invalid light index.\n");
    }
}

void turnOffLight(int index) {
    if (index >= 0 && index < num_of_lights) {
        lights[index].is_on = 0;
        printf("%s is now OFF.\n", lights[index].name);
    } else {
        printf("Invalid light index.\n");
    }
}

void setBrightness(int index, int brightness) {
    if (index >= 0 && index < num_of_lights && brightness >= 0 && brightness <= 100) {
        lights[index].brightness = brightness;
        printf("Brightness of %s set to %d%%.\n", lights[index].name, brightness);
    } else {
        printf("Invalid index or brightness value.\n");
    }
}

void displayLights() {
    printf("\n--- Current Smart Lights Status ---\n");
    for (int i = 0; i < num_of_lights; i++) {
        printf("%s | Status: %s | Brightness: %d%%\n",
            lights[i].name,
            lights[i].is_on ? "ON" : "OFF",
            lights[i].brightness);
    }
    printf("----------------------------------\n");
}

int getTimeOfDay() {
    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    return tm_info->tm_hour;
}

void automatedLighting() {
    int hour = getTimeOfDay();
    if (hour >= 18 || hour < 6) { // Evening/Night
        for (int i = 0; i < num_of_lights; i++) {
            turnOnLight(i);
            setBrightness(i, 70);
        }
    } else { // Day
        for (int i = 0; i < num_of_lights; i++) {
            turnOffLight(i);
        }
    }
}

int main() {
    initializeLights();
    
    addLight("Living Room Lamp");
    addLight("Kitchen Light");
    addLight("Bedroom Light");
    
    automatedLighting();
    
    while (1) {
        displayLights();
        
        char command[50];
        printf("Enter command (add, on <index>, off <index>, set <index> <brightness>, exit): ");
        fgets(command, sizeof(command), stdin);
        
        if (strncmp(command, "add", 3) == 0) {
            char name[NAME_LENGTH];
            sscanf(command, "add %s", name);
            addLight(name);
        } else if (strncmp(command, "on", 2) == 0) {
            int index;
            sscanf(command, "on %d", &index);
            turnOnLight(index - 1); // -1 for zero-based index
        } else if (strncmp(command, "off", 3) == 0) {
            int index;
            sscanf(command, "off %d", &index);
            turnOffLight(index - 1);
        } else if (strncmp(command, "set", 3) == 0) {
            int index, brightness;
            sscanf(command, "set %d %d", &index, &brightness);
            setBrightness(index - 1, brightness);
        } else if (strncmp(command, "exit", 4) == 0) {
            printf("Exiting Smart Home System.\n");
            break;
        } else {
            printf("Unknown command!\n");
        }
        
        sleep(1);
    }
    
    return 0;
}