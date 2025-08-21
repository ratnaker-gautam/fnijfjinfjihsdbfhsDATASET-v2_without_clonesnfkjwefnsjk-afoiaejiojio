//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define MAX_READINGS 100
#define FILENAME "temperature_log.txt"

typedef struct {
    time_t timestamp;
    float temperature;
} TemperatureReading;

void log_temperature(TemperatureReading readings[], int count) {
    FILE *file = fopen(FILENAME, "a");
    if (!file) {
        perror("Failed to open log file");
        exit(EXIT_FAILURE);
    }
    
    for (int i = 0; i < count; i++) {
        fprintf(file, "%ld,%.2f\n", readings[i].timestamp, readings[i].temperature);
    }
    
    fclose(file);
}

float read_temperature_sensor() {
    // Simulate reading a temperature value
    return (float)(rand() % 401) / 10.0 - 20.0; // Values between -20.0 and 20.0
}

void print_temperature_log(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open log file");
        return;
    }
    
    printf("Temperature Log:\n");
    char line[50];
    while (fgets(line, sizeof(line), file)) {
        printf("%s", line);
    }
    
    fclose(file);
}

int main() {
    srand(time(NULL)); // Initialize random number generator
    TemperatureReading readings[MAX_READINGS];
    int read_count = 0;
    const int interval = 5; // 5 seconds
    char command;

    while (read_count < MAX_READINGS) {
        readings[read_count].temperature = read_temperature_sensor();
        readings[read_count].timestamp = time(NULL);
        printf("New reading: %.2f°C at %s", readings[read_count].temperature, ctime(&readings[read_count].timestamp));
        
        read_count++;
        sleep(interval); // Wait for the next interval
        
        if (read_count % 10 == 0) { // Log every 10 readings
            log_temperature(readings + (read_count - 10), 10);
        }

        printf("Press 'p' to print the log, or 'q' to quit: ");
        command = getchar();
        getchar(); // Consume newline

        if (command == 'p') {
            print_temperature_log(FILENAME);
        } else if (command == 'q') {
            break;
        }
    }

    printf("Monitoring finished.\n");
    return 0;
}