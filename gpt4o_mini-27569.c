//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAX_ENTRIES 50
#define WARNING_TEMP 100
#define CRITICAL_TEMP 120

typedef struct {
    time_t timestamp;
    float temperature;
} TemperatureEntry;

TemperatureEntry records[MAX_ENTRIES];
int record_count = 0;

void log_temperature(float temp) {
    if (record_count < MAX_ENTRIES) {
        records[record_count].timestamp = time(NULL);
        records[record_count].temperature = temp;
        record_count++;
    } else {
        printf("Record storage full! Oldest record discarded.\n");
        for (int i = 1; i < MAX_ENTRIES; i++) {
            records[i-1] = records[i];
        }
        records[MAX_ENTRIES - 1].timestamp = time(NULL);
        records[MAX_ENTRIES - 1].temperature = temp;
    }
}

void display_records() {
    printf("=== Temperature Log ===\n");
    for (int i = 0; i < record_count; i++) {
        char buf[30];
        struct tm *tm_info = localtime(&records[i].timestamp);
        strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", tm_info);
        printf("Time: %s, Temp: %.2f\n", buf, records[i].temperature);
    }
    printf("=======================\n");
}

float simulate_temperature_reading() {
    // Simulated temperature reading. Alter it as needed.
    return (float)(rand() % 140);
}

void display_warning(float temp) {
    if (temp >= WARNING_TEMP && temp < CRITICAL_TEMP) {
        printf("WARNING: High temperature detected: %.2f\n", temp);
    } else if (temp >= CRITICAL_TEMP) {
        printf("CRITICAL ALERT: Temperature excess! %.2f\n", temp);
    }
}

void wait_for_next_reading(int seconds) {
    for (int i = 0; i < seconds; i++) {
        printf("Waiting for next reading... %d seconds remaining.\r", seconds - i);
        fflush(stdout);
        sleep(1);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    printf("Welcome to the Temperature Monitoring System\n");
    
    while (1) {
        float temp_reading = simulate_temperature_reading();
        log_temperature(temp_reading);
        display_warning(temp_reading);
        display_records();

        // Simulate a delay for the next reading
        wait_for_next_reading(10);
    }

    return 0;
}