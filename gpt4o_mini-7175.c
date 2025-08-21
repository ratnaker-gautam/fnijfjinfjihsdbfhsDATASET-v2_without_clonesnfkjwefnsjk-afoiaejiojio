//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <string.h>
#include <signal.h>

#define THRESHOLD 80
#define LOG_FILE "temperature_log.txt"

typedef struct {
    float current_temp;
    time_t timestamp;
} TemperatureRead;

void log_temperature(TemperatureRead temp_read) {
    FILE *file = fopen(LOG_FILE, "a");
    if (file == NULL) {
        perror("Could not open log file");
        exit(EXIT_FAILURE);
    }

    char time_str[100];
    struct tm *timeinfo;

    timeinfo = localtime(&temp_read.timestamp);
    strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", timeinfo);
    fprintf(file, "[%s] Temperature: %.2f°C\n", time_str, temp_read.current_temp);
    
    fclose(file);
}

void signal_handler(int signal) {
    printf("\nCaught signal %d, shutting down temperature monitor...\n", signal);
    exit(EXIT_SUCCESS);
}

float read_temperature() {
    // Simulating temperature reading
    return rand() % 100; // Random temperature between 0-99 degrees Celsius
}

void display_warning(float temperature) {
    printf("\033[1;31mWARNING: High Temperature Detected! %.2f°C\033[0m\n", temperature);
}

int main() {
    srand(time(NULL));
    
    signal(SIGINT, signal_handler);
    signal(SIGTERM, signal_handler);
    
    printf("Initializing Cyberpunk Thermo-Monitor...\n");
    printf("System Booting Up...\n");

    while (1) {
        TemperatureRead temp_read;
        temp_read.current_temp = read_temperature();
        temp_read.timestamp = time(NULL);

        log_temperature(temp_read);
        
        if (temp_read.current_temp > THRESHOLD) {
            display_warning(temp_read.current_temp);
        } else {
            printf("\033[1;32mCurrent Temperature: %.2f°C\033[0m\n", temp_read.current_temp);
        }

        // Sleep before the next reading
        sleep(2);
    }

    return 0;
}