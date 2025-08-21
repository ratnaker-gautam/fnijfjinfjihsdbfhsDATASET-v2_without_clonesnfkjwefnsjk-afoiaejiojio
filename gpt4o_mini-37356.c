//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LIGHTS 10

typedef struct {
    char name[50];
    int brightness; // Range 0-100
    int is_on; // 1 for ON, 0 for OFF
} SmartLight;

SmartLight lights[MAX_LIGHTS];
int light_count = 0;

void add_light(const char* name) {
    if (light_count < MAX_LIGHTS) {
        strcpy(lights[light_count].name, name);
        lights[light_count].brightness = 0;
        lights[light_count].is_on = 0;
        light_count++;
        printf("Light '%s' added successfully!\n", name);
    } else {
        printf("Maximum number of lights reached. Cannot add more.\n");
    }
}

void remove_light(const char* name) {
    for (int i = 0; i < light_count; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            for (int j = i; j < light_count - 1; j++) {
                lights[j] = lights[j + 1]; // Shift lights left
            }
            light_count--;
            printf("Light '%s' removed successfully!\n", name);
            return;
        }
    }
    printf("Light '%s' not found.\n", name);
}

void turn_on_light(const char* name) {
    for (int i = 0; i < light_count; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].is_on = 1;
            printf("Light '%s' is now ON.\n", name);
            return;
        }
    }
    printf("Light '%s' not found.\n", name);
}

void turn_off_light(const char* name) {
    for (int i = 0; i < light_count; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].is_on = 0;
            printf("Light '%s' is now OFF.\n", name);
            return;
        }
    }
    printf("Light '%s' not found.\n", name);
}

void set_brightness(const char* name, int brightness) {
    if (brightness < 0 || brightness > 100) {
        printf("Brightness must be between 0 and 100.\n");
        return;
    }
    for (int i = 0; i < light_count; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].brightness = brightness;
            printf("Brightness for light '%s' set to %d%%.\n", name, brightness);
            return;
        }
    }
    printf("Light '%s' not found.\n", name);
}

void list_lights() {
    if (light_count == 0) {
        printf("No lights available.\n");
        return;
    }
    printf("Current lights:\n");
    for (int i = 0; i < light_count; i++) {
        printf("  %s - Status: %s, Brightness: %d%%\n",
               lights[i].name,
               lights[i].is_on ? "ON" : "OFF",
               lights[i].brightness);
    }
}

void simulate_day_night_cycle() {
    printf("Starting day/night cycle simulation...\n");
    for (int hour = 0; hour < 24; hour++) {
        if (hour < 6 || hour >= 18) {
            printf("It's night time. Turning on all lights.\n");
            for (int i = 0; i < light_count; i++) {
                turn_on_light(lights[i].name);
                set_brightness(lights[i].name, 50); // Set to 50% brightness at night
            }
        } else {
            printf("It's day time. Turning off all lights.\n");
            for (int i = 0; i < light_count; i++) {
                turn_off_light(lights[i].name);
            }
        }
        sleep(1); // Simulate the time passing
    }
}

int main() {
    add_light("Living Room");
    add_light("Bedroom");
    add_light("Kitchen");

    list_lights();

    turn_on_light("Living Room");
    set_brightness("Living Room", 75);
    turn_off_light("Bedroom");

    list_lights();

    remove_light("Kitchen");
    list_lights();

    simulate_day_night_cycle();

    return 0;
}