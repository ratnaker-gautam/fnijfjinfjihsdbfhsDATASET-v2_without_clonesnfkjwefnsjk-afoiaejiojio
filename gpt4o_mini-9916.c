//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define MAX_ENTRIES 100
#define ALERT_THRESHOLD 75.0

typedef struct {
    time_t timestamp;
    float temperature;
} TemperatureEntry;

void log_temperature(float temp, TemperatureEntry log[], int *index) {
    if (*index < MAX_ENTRIES) {
        log[*index].timestamp = time(NULL);
        log[*index].temperature = temp;
        (*index)++;
    } else {
        printf("Log is full. Unable to log temperature.\n");
    }
}

void display_log(TemperatureEntry log[], int index) {
    printf("\nTemperature Log:\n");
    printf("---------------------------------------------------\n");
    printf("| %-20s | %-15s |\n", "Timestamp", "Temperature (°C)");
    printf("---------------------------------------------------\n");
    
    for (int i = 0; i < index; ++i) {
        struct tm *time_info = localtime(&log[i].timestamp);
        char time_string[20];
        strftime(time_string, sizeof(time_string), "%Y-%m-%d %H:%M:%S", time_info);
        
        printf("| %-20s | %-15.2f |\n", time_string, log[i].temperature);
    }
    printf("---------------------------------------------------\n");
}

void check_alert(float temp) {
    if (temp > ALERT_THRESHOLD) {
        printf("ALERT: Temperature exceeded threshold! Current: %.2f°C\n", temp);
    }
}

float simulated_temperature_reading() {
    // Simulate a temperature reading between 60 and 90 degrees Celsius
    return (float)(rand() % 310) / 4.0 + 60.0; 
}

int main() {
    TemperatureEntry log[MAX_ENTRIES];
    int log_index = 0;
    srand(time(0)); // Seed random number generator

    while (1) {
        float current_temp = simulated_temperature_reading();
        
        log_temperature(current_temp, log, &log_index);
        check_alert(current_temp);
        
        display_log(log, log_index);

        // Wait for 5 seconds before next reading
        sleep(5);
    }

    return 0;
}