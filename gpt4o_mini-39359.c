//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIGHTS 10
#define MAX_NAME_SIZE 30

typedef struct {
    char name[MAX_NAME_SIZE];
    int brightness; // from 0 to 100
    int isOn; // 1 for ON, 0 for OFF
} SmartLight;

SmartLight lights[MAX_LIGHTS];
int light_count = 0;

void initialize_lights() {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        strcpy(lights[i].name, "");
        lights[i].brightness = 0;
        lights[i].isOn = 0;
    }
}

void add_light(const char *name) {
    if (light_count >= MAX_LIGHTS) {
        printf("Error: Cannot add more lights\n");
        return;
    }
    strncpy(lights[light_count].name, name, MAX_NAME_SIZE - 1);
    lights[light_count].name[MAX_NAME_SIZE - 1] = '\0'; // Ensure null-termination
    lights[light_count].brightness = 100; // default to max brightness
    lights[light_count].isOn = 0; // default to OFF
    light_count++;
    printf("Light '%s' added!\n", name);
}

void toggle_light(const char *name) {
    for (int i = 0; i < light_count; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].isOn = !lights[i].isOn; // Toggle state
            printf("Light '%s' is now %s\n", name, lights[i].isOn ? "ON" : "OFF");
            return;
        }
    }
    printf("Light '%s' not found\n", name);
}

void set_brightness(const char *name, int brightness) {
    for (int i = 0; i < light_count; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            if (brightness < 0 || brightness > 100) {
                printf("Error: Brightness must be between 0 and 100\n");
                return;
            }
            lights[i].brightness = brightness;
            printf("Brightness of '%s' set to %d\n", name, brightness);
            return;
        }
    }
    printf("Light '%s' not found\n", name);
}

void show_lights() {
    printf("Current Lights:\n");
    for (int i = 0; i < light_count; i++) {
        printf("Name: %s, Brightness: %d, Status: %s\n", 
            lights[i].name, 
            lights[i].brightness, 
            lights[i].isOn ? "ON" : "OFF");
    }
}

void turn_off_all() {
    for (int i = 0; i < light_count; i++) {
        lights[i].isOn = 0;
    }
    printf("All lights turned off!\n");
}

int main() {
    initialize_lights();

    add_light("Living Room");
    add_light("Bedroom");
    add_light("Kitchen");

    show_lights();

    toggle_light("Living Room");
    set_brightness("Kitchen", 70);

    show_lights();

    toggle_light("Bedroom");
    set_brightness("Bedroom", 50);

    turn_off_all();

    show_lights();
    
    return 0;
}