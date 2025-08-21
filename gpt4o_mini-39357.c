//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_DEVICES 10

typedef struct {
    char name[50];
    int is_on;
} Device;

Device lights[MAX_DEVICES];
Device thermostat;
Device security_system;

void initialize_devices() {
    for (int i = 0; i < MAX_DEVICES; i++) {
        snprintf(lights[i].name, sizeof(lights[i].name), "Living Room Light %d", i + 1);
        lights[i].is_on = 0; // Off by default
    }
    strcpy(thermostat.name, "Thermostat");
    thermostat.is_on = 0; // Off by default
    strcpy(security_system.name, "Security System");
    security_system.is_on = 0; // Off by default
}

void toggle_light(int light_index) {
    lights[light_index].is_on = !lights[light_index].is_on;
    printf("Toggled %s: %s\n", lights[light_index].name, lights[light_index].is_on ? "On" : "Off");
}

void set_thermostat(int temperature) {
    printf("%s set to %d degrees.\n", thermostat.name, temperature);
    thermostat.is_on = 1; // Turn it on
}

void activate_security_system() {
    security_system.is_on = 1;
    printf("%s activated!\n", security_system.name);
}

void deactivate_security_system() {
    security_system.is_on = 0;
    printf("%s deactivated!\n", security_system.name);
}

void random_event() {
    srand(time(NULL));
    int event_type = rand() % 4;
    int light_index = rand() % MAX_DEVICES;

    switch (event_type) {
        case 0:
            toggle_light(light_index);
            break;
        case 1:
            set_thermostat(22 + (rand() % 5)); // Random temperature 22 to 26
            break;
        case 2:
            activate_security_system();
            break;
        case 3:
            deactivate_security_system();
            break;
    }
}

void check_and_control_daytime() {
    time_t now;
    time(&now);
    struct tm *local = localtime(&now);
    
    if (local->tm_hour >= 6 && local->tm_hour < 18) {
        // Daytime - turn on lights if it's dark
        for (int i = 0; i < MAX_DEVICES; i++) {
            if (!lights[i].is_on) {
                toggle_light(i);
            }
        }
        set_thermostat(20); // Cooler during the day
    } else {
        // Nighttime - turn off lights
        for (int i = 0; i < MAX_DEVICES; i++) {
            if (lights[i].is_on) {
                toggle_light(i);
            }
        }
        set_thermostat(24); // Warmer at night
    }
}

void simulate_home_automation() {
    printf("Initializing Smart Home System...\n");
    initialize_devices();
    
    printf("Ready to go! Monitoring your home...\n");

    while (1) {
        check_and_control_daytime();

        // Simulating a random event every 10 seconds
        for (int i = 0; i < 10; i++) {
            sleep(1);
        }
        random_event();
    }
}

int main() {
    simulate_home_automation();
    return 0;
}