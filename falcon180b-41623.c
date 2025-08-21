//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>

// Global variables
double current_temperature, target_temperature;
bool heating_element_on;
int fan_speed;

void init() {
    current_temperature = 20.0; // Room temperature at startup
    target_temperature = 25.0; // Desired temperature
    heating_element_on = false;
    fan_speed = 0;
}

void update_temperature() {
    current_temperature += (target_temperature - current_temperature) / 10.0; // Simple PID controller
}

void adjust_heating_element() {
    if (current_temperature < target_temperature - 1.0) {
        heating_element_on = true;
    } else if (current_temperature > target_temperature + 1.0) {
        heating_element_on = false;
    }
}

void adjust_fan_speed() {
    if (current_temperature < target_temperature - 0.5) {
        fan_speed++;
    } else if (current_temperature > target_temperature + 0.5) {
        fan_speed--;
    }
}

void display_status() {
    printf("Current temperature: %.1f°C\n", current_temperature);
    printf("Target temperature: %.1f°C\n", target_temperature);
    printf("Heating element: %s\n", heating_element_on? "On" : "Off");
    printf("Fan speed: %d\n", fan_speed);
}

int main() {
    init();

    while (true) {
        update_temperature();
        adjust_heating_element();
        adjust_fan_speed();
        display_status();

        sleep(1); // Wait for 1 second before updating again
    }

    return 0;
}