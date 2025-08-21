//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LIGHTS 10
#define NAME_LENGTH 50
#define SLEEP_DURATION 1

typedef struct {
    char name[NAME_LENGTH];
    int is_on;
    int brightness; // Range from 0 to 100
    struct tm schedule; // Holds a schedule for turning the light on
} SmartLight;

SmartLight lights[MAX_LIGHTS];
int light_count = 0;

// Function to add a new smart light
void add_light(const char *name) {
    if (light_count < MAX_LIGHTS) {
        strncpy(lights[light_count].name, name, NAME_LENGTH);
        lights[light_count].is_on = 0; // Initially off
        lights[light_count].brightness = 0; // Initially 0
        light_count++;
        printf("Added light: %s\n", name);
    } else {
        printf("Light limit reached!\n");
    }
}

// Function to toggle the state of a light
void toggle_light(int index) {
    if (index >= 0 && index < light_count) {
        lights[index].is_on = !lights[index].is_on;
        printf("%s is now %s\n", lights[index].name, lights[index].is_on ? "ON" : "OFF");
    } else {
        printf("Invalid light index!\n");
    }
}

// Function to set brightness of a light
void set_brightness(int index, int brightness) {
    if (index >= 0 && index < light_count) {
        if (brightness >= 0 && brightness <= 100) {
            lights[index].brightness = brightness;
            printf("%s brightness set to %d%%\n", lights[index].name, lights[index].brightness);
        } else {
            printf("Brightness must be between 0 and 100!\n");
        }
    } else {
        printf("Invalid light index!\n");
    }
}

// Function to set a schedule for a light
void set_light_schedule(int index, int hour, int minute) {
    if (index >= 0 && index < light_count) {
        lights[index].schedule.tm_hour = hour;
        lights[index].schedule.tm_min = minute;
        lights[index].schedule.tm_sec = 0;
        printf("Scheduled %s to turn ON at %02d:%02d\n", lights[index].name, hour, minute);
    } else {
        printf("Invalid light index!\n");
    }
}

// Function to display all lights and their status
void display_lights() {
    printf("\nCurrent Light Status:\n");
    for (int i = 0; i < light_count; i++) {
        printf("%d. %s - Status: %s, Brightness: %d%%\n", 
               i, lights[i].name, lights[i].is_on ? "ON" : "OFF", lights[i].brightness);
    }
}

// Function to simulate checking and activating scheduled lights
void check_and_activate_schedules() {
    time_t now;
    struct tm *local;

    while (1) {
        sleep(SLEEP_DURATION);
        now = time(NULL);
        local = localtime(&now);

        for (int i = 0; i < light_count; i++) {
            if (local->tm_hour == lights[i].schedule.tm_hour && local->tm_min == lights[i].schedule.tm_min) {
                lights[i].is_on = 1; // Turn light ON
                printf("Automatically turned ON: %s\n", lights[i].name);
            }
        }
    }
}

int main() {
    add_light("Living Room");
    add_light("Kitchen");
    add_light("Bedroom");
    add_light("Hallway");

    display_lights();

    toggle_light(1); // Turn on Kitchen Light
    set_brightness(1, 75); // Set Kitchen Light Brightness

    set_light_schedule(0, 18, 0); // Schedule Living Room Light to turn on at 18:00
    set_light_schedule(2, 22, 0); // Schedule Bedroom Light to turn on at 22:00

    // The check_and_activate_schedules runs forever in this example,
    // you might want to run it in a separate thread in a real application
    check_and_activate_schedules();

    return 0;
}