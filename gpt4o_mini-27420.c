//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define THRESHOLD_HIGH 75
#define THRESHOLD_LOW 30
#define SLEEP_TIME 5

typedef struct {
    float current_temp;
    float avg_temp;
    int read_count;
} TempMonitor;

void init_monitor(TempMonitor *monitor) {
    monitor->current_temp = 0.0;
    monitor->avg_temp = 0.0;
    monitor->read_count = 0;
}

float read_temperature() {
    // Simulate reading from a temperature sensor
    return (rand() % 100) + ((float)(rand() % 100) / 100); // Random float between 0 and 100
}

void update_average(TempMonitor *monitor) {
    monitor->read_count++;
    monitor->avg_temp = ((monitor->avg_temp * (monitor->read_count - 1)) + monitor->current_temp) / monitor->read_count;
}

void display_temperature(TempMonitor *monitor) {
    printf("Current Temperature: %.2f °C\n", monitor->current_temp);
    printf("Average Temperature: %.2f °C\n", monitor->avg_temp);
}

void check_threshold(TempMonitor *monitor) {
    if (monitor->current_temp > THRESHOLD_HIGH) {
        printf("Warning: Temperature exceeds the high threshold! Current: %.2f °C\n", monitor->current_temp);
    } else if (monitor->current_temp < THRESHOLD_LOW) {
        printf("Alert: Temperature below the low threshold! Current: %.2f °C\n", monitor->current_temp);
    }
}

int main() {
    TempMonitor monitor;
    init_monitor(&monitor);
    srand(time(NULL));

    while (1) {
        monitor.current_temp = read_temperature();
        update_average(&monitor);
        display_temperature(&monitor);
        check_threshold(&monitor);
        sleep(SLEEP_TIME);
    }

    return 0;
}