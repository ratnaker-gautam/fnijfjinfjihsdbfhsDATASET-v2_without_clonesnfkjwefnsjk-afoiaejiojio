//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define MAX_TEMPERATURE 100
#define MIN_TEMPERATURE -40
#define WARNING_THRESHOLD 75
#define SAMPLING_INTERVAL 5

typedef struct {
    float current_temperature;
    float average_temperature;
    int readings_count;
} TemperatureMonitor;

void initialize_monitor(TemperatureMonitor *monitor) {
    monitor->current_temperature = 0.0;
    monitor->average_temperature = 0.0;
    monitor->readings_count = 0;
}

float read_temperature() {
    // Simulating a temperature reading in a realistic range
    return (rand() % (MAX_TEMPERATURE - MIN_TEMPERATURE + 1)) + MIN_TEMPERATURE;
}

void update_average(TemperatureMonitor *monitor) {
    // Update average based on readings
    if (monitor->readings_count > 0) {
        monitor->average_temperature = (monitor->average_temperature * (monitor->readings_count - 1) + monitor->current_temperature) / monitor->readings_count;
    } else {
        monitor->average_temperature = monitor->current_temperature;
    }
}

void print_report(TemperatureMonitor *monitor) {
    printf("Current Temperature: %.2f°C\n", monitor->current_temperature);
    printf("Average Temperature: %.2f°C\n", monitor->average_temperature);
    
    if (monitor->current_temperature > WARNING_THRESHOLD) {
        printf("Warning: Temperature exceeds safe threshold!\n");
    }
}

void log_temperature(TemperatureMonitor *monitor) {
    FILE *logfile = fopen("temperature_log.txt", "a");
    if (!logfile) {
        perror("Failed to open log file");
        exit(EXIT_FAILURE);
    }
    time_t now = time(NULL);
    fprintf(logfile, "Time: %sTemperature: %.2f°C\tAverage: %.2f°C\n", ctime(&now), monitor->current_temperature, monitor->average_temperature);
    fclose(logfile);
}

void start_monitoring() {
    TemperatureMonitor monitor;
    initialize_monitor(&monitor);
    
    printf("Starting Temperature Monitor...\n");
    
    while (1) {
        monitor.current_temperature = read_temperature();
        monitor.readings_count++;

        update_average(&monitor);
        print_report(&monitor);
        log_temperature(&monitor);
        
        sleep(SAMPLING_INTERVAL); // Wait before the next reading
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    start_monitoring();
    return 0;
}