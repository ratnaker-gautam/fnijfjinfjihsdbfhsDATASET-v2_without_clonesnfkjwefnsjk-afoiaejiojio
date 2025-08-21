//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> // for sleep function
#include <time.h>   // for time function

#define MAX_TEMPERATURE 100 // Maximum temperature threshold
#define MIN_TEMPERATURE 0   // Minimum temperature threshold

typedef struct TemperatureSensor {
    char id[10];
    float current_temperature;
} TemperatureSensor;

void display_header() {
    printf("==================================\n");
    printf("        TEMPERATURE MONITOR       \n");
    printf("==================================\n");
}

void display_footer() {
    printf("==================================\n");
    printf("       END OF TEMPERATURE        \n");
    printf("==================================\n");
}

void initialize_sensor(TemperatureSensor *sensor, const char *id) {
    strcpy(sensor->id, id);
    sensor->current_temperature = (float)(rand() % (MAX_TEMPERATURE + 1)); // Random temperature between 0 and MAX
}

void display_temperature(TemperatureSensor *sensor) {
    printf("Sensor ID: %s | Current Temperature: %.2f°C\n", sensor->id, sensor->current_temperature);
}

void check_temperature(TemperatureSensor *sensor) {
    if (sensor->current_temperature > MAX_TEMPERATURE) {
        printf("ALERT: %s is above the maximum threshold!\n", sensor->id);
    } else if (sensor->current_temperature < MIN_TEMPERATURE) {
        printf("ALERT: %s is below the minimum threshold!\n", sensor->id);
    } else {
        printf("%s is within safe temperature range.\n", sensor->id);
    }
}

float read_temperature() {
    return (float)(rand() % (MAX_TEMPERATURE + 1)); // Simulate reading temperature
}

void update_temperature(TemperatureSensor *sensor) {
    sensor->current_temperature = read_temperature();
}

int main() {
    srand(time(NULL)); // Seed for random generator
    TemperatureSensor sensor1, sensor2;

    initialize_sensor(&sensor1, "Sensor1");
    initialize_sensor(&sensor2, "Sensor2");

    display_header();

    while (1) {
        update_temperature(&sensor1);
        update_temperature(&sensor2);
        
        display_temperature(&sensor1);
        display_temperature(&sensor2);
        
        check_temperature(&sensor1);
        check_temperature(&sensor2);
        
        printf("Monitoring... (CTRL+C to exit)\n\n");
        
        sleep(2); // Pause for 2 seconds before next update
    }

    display_footer();
    return 0;
}