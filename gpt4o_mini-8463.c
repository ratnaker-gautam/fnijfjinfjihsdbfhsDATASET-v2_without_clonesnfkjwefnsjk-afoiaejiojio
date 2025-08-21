//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAX_READINGS 100
#define MAX_ALERTS 10

typedef struct {
    float temperature;
    time_t timestamp;
} TemperatureReading;

typedef struct {
    char alert_message[256];
    time_t timestamp;
} Alert;

TemperatureReading readings[MAX_READINGS];
int current_reading_index = 0;
Alert alerts[MAX_ALERTS];
int alert_index = 0;

void log_temperature(float temperature) {
    if (current_reading_index < MAX_READINGS) {
        readings[current_reading_index].temperature = temperature;
        readings[current_reading_index].timestamp = time(NULL);
        current_reading_index++;
    } else {
        printf("Temperature log is full!\n");
    }
}

void check_temperature(float temperature) {
    if (temperature > 75.0) {
        if (alert_index < MAX_ALERTS) {
            snprintf(alerts[alert_index].alert_message, sizeof(alerts[alert_index].alert_message),
                     "High temperature alert: %.2f at %s", temperature, ctime(&(time_t){time(NULL)}));
            alerts[alert_index].timestamp = time(NULL);
            alert_index++;
            printf("Alert: %s", alerts[alert_index - 1].alert_message);
        } else {
            printf("Alert log is full! Cannot log more alerts.\n");
        }
    }
}

void display_readings() {
    printf("\n--- Temperature Readings ---\n");
    for (int i = 0; i < current_reading_index; i++) {
        printf("Reading %d: %.2f °C, Timestamp: %s",
               i + 1, readings[i].temperature, ctime(&(readings[i].timestamp)));
    }
}

void display_alerts() {
    printf("\n--- Alerts ---\n");
    for (int i = 0; i < alert_index; i++) {
        printf("Alert %d: %s", i + 1, alerts[i].alert_message);
    }
}

float generate_random_temperature() {
    return (float)(rand() % 100); // Random temperature between 0 and 99
}

int main() {
    srand(time(NULL));
    
    printf("Temperature Monitoring System\n");
    
    while (1) {
        float temperature = generate_random_temperature();
        log_temperature(temperature);
        check_temperature(temperature);
        
        display_readings();
        display_alerts();

        sleep(5); // Wait for 5 seconds before the next reading
    }

    return 0;
}