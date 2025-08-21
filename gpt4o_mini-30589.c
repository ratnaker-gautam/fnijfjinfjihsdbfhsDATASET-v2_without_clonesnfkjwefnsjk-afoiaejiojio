//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LOG_ENTRIES 100
#define THRESHOLD_TEMP 75.0

typedef struct {
    time_t timestamp;
    float temperature;
} TemperatureLog;

// Function prototypes
void log_temperature(TemperatureLog *logs, int *log_count, float temp);
void display_logs(TemperatureLog *logs, int log_count);
float get_temperature_reading();
void check_alert(float temperature);
void display_alert(const char *message);

int main() {
    TemperatureLog logs[MAX_LOG_ENTRIES];
    int log_count = 0;
    float temperature;

    printf("Temperature Monitor Initialized.\n");

    // Main monitoring loop
    while (log_count < MAX_LOG_ENTRIES) {
        temperature = get_temperature_reading();
        log_temperature(logs, &log_count, temperature);
        check_alert(temperature);

        // Simulate periodic reading
        sleep(2); // sleep for 2 seconds
    }

    printf("Temperature logging complete. Displaying logs:\n");
    display_logs(logs, log_count);
    return 0;
}

// Function to log the temperature
void log_temperature(TemperatureLog *logs, int *log_count, float temp) {
    if (*log_count < MAX_LOG_ENTRIES) {
        logs[*log_count].timestamp = time(NULL);
        logs[*log_count].temperature = temp;
        (*log_count)++;
    } else {
        printf("Log is full. Cannot log new temperature.\n");
    }
}

// Function to display all logged temperatures
void display_logs(TemperatureLog *logs, int log_count) {
    printf("Timestamp\t\tTemperature (°F)\n");
    for (int i = 0; i < log_count; i++) {
        char buffer[26];
        struct tm* tm_info;

        tm_info = localtime(&logs[i].timestamp);
        strftime(buffer, 26, "%Y-%m-%d %H:%M:%S", tm_info);
        printf("%s\t%.2f\n", buffer, logs[i].temperature);
    }
}

// Simulate getting a temperature reading from a sensor
float get_temperature_reading() {
    // For example, return a random temperature between 60.0 and 85.0
    return (rand() % 2500) / 100.0 + 60.0; // Random temp: [60.0, 85.0]
}

// Function to check the temperature and possibly trigger an alert
void check_alert(float temperature) {
    if (temperature > THRESHOLD_TEMP) {
        display_alert("High temperature alert! Take necessary actions.");
    }
}

// Function to display alert message
void display_alert(const char *message) {
    printf("ALERT: %s\n", message);
}