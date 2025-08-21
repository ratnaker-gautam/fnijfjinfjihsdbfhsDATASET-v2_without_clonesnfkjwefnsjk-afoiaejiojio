//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define MAX_LOG_ENTRIES 100
#define TEMP_THRESHOLD 30.0

typedef struct {
    time_t timestamp;
    float temperature;
} TempLogEntry;

TempLogEntry logs[MAX_LOG_ENTRIES];
int log_index = 0;

void log_temperature(float temperature) {
    if (log_index < MAX_LOG_ENTRIES) {
        logs[log_index].timestamp = time(NULL);
        logs[log_index].temperature = temperature;
        log_index++;
    } else {
        printf("Log is full. Cannot log new temperature.\n");
    }
}

void save_log_to_file(const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        perror("Failed to open log file");
        return;
    }
    for (int i = 0; i < log_index; i++) {
        fprintf(file, "Timestamp: %ld, Temperature: %.2f°C\n", logs[i].timestamp, logs[i].temperature);
    }
    fclose(file);
    printf("Log saved to %s\n", filename);
}

float get_simulated_temperature() {
    return (rand() % 501) / 10.0; // Generate a temperature between 0.0 and 50.0 degrees Celsius
}

void monitor_temperature() {
    while (1) {
        float current_temp = get_simulated_temperature();
        printf("Current Temperature: %.2f°C\n", current_temp);
        log_temperature(current_temp);

        if (current_temp > TEMP_THRESHOLD) {
            printf("ALERT! Temperature crossed the threshold: %.2f°C\n", current_temp);
        }

        sleep(2); // Wait for 2 seconds before the next reading
    }
}

int main() {
    char user_command;

    srand(time(NULL)); // Seed random number generator
    printf("Welcome to the Smart Home Temperature Monitor!\n");
    printf("Press 'm' to start monitoring, 's' to save logs and stop monitoring, 'q' to quit.\n");

    while (1) {
        user_command = getchar();
        getchar(); // Consume the newline character

        if (user_command == 'm') {
            printf("Starting temperature monitoring...\n");
            monitor_temperature();
        } else if (user_command == 's') {
            save_log_to_file("temperature_log.txt");
        } else if (user_command == 'q') {
            printf("Exiting the program. Goodbye!\n");
            break;
        } else {
            printf("Invalid command. Please use 'm', 's', or 'q'.\n");
        }
    }

    return 0;
}