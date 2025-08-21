//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define MAX_READINGS 100
#define TEMP_THRESHOLD 30.0

typedef struct {
    float readings[MAX_READINGS];
    int count;
} TempMonitor;

void initialize_temp_monitor(TempMonitor *tm) {
    tm->count = 0;
}

void add_reading(TempMonitor *tm, float temp) {
    if (tm->count < MAX_READINGS) {
        tm->readings[tm->count++] = temp;
    } else {
        printf("Maximum readings reached. Cannot add more readings.\n");
    }
}

float get_average_temp(TempMonitor *tm) {
    if (tm->count == 0) return 0.0;

    float sum = 0.0;
    for (int i = 0; i < tm->count; i++) {
        sum += tm->readings[i];
    }
    return sum / tm->count;
}

void check_temp_alert(float temp) {
    if (temp > TEMP_THRESHOLD) {
        printf("Alert! Temperature has exceeded the threshold: %.2f°C\n", temp);
    }
}

void display_temp_readings(TempMonitor *tm) {
    printf("Temperature Readings:\n");
    for (int i = 0; i < tm->count; i++) {
        printf("Reading %d: %.2f°C\n", i + 1, tm->readings[i]);
    }
}

void simulate_temperature_reading(TempMonitor *tm) {
    srand(time(0));
    for (int i = 0; i < MAX_READINGS; i++) {
        float simulated_temp = ((rand() % 1000) / 100.0) - 10; // Simulate temperatures between -10.0 and 10.0
        add_reading(tm, simulated_temp);
        check_temp_alert(simulated_temp);
        sleep(1); // Simulate 1 second interval between readings
    }
}

int main() {
    TempMonitor monitor;
    initialize_temp_monitor(&monitor);

    printf("Starting temperature monitoring...\n");
    
    simulate_temperature_reading(&monitor);

    printf("Calculating average temperature...\n");
    float avg_temp = get_average_temp(&monitor);
    printf("Average Temperature: %.2f°C\n", avg_temp);

    display_temp_readings(&monitor);

    return 0;
}