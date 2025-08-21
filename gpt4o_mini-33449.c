//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define TEMP_THRESHOLD 75.0
#define MONITOR_INTERVAL 5 // seconds

typedef struct {
    float current_temp;
    float max_temp;
    float min_temp;
    time_t last_updated;
} TemperatureData;

void initialize_temperature(TemperatureData *data) {
    data->current_temp = 70.0 + (rand() % 100) / 10.0; // Random starting temp between 70.0 and 80.0
    data->max_temp = data->current_temp;
    data->min_temp = data->current_temp;
    data->last_updated = time(NULL);
}

float read_temperature() {
    // Simulate a sensor reading
    return 70.0 + (rand() % 100) / 10.0 + (rand() % 5) * ((rand() % 2 == 0) ? 1 : -1);
}

void update_temperature(TemperatureData *data) {
    data->current_temp = read_temperature();
    if (data->current_temp > data->max_temp) {
        data->max_temp = data->current_temp;
    }
    if (data->current_temp < data->min_temp) {
        data->min_temp = data->current_temp;
    }
    data->last_updated = time(NULL);
}

void display_temperature(const TemperatureData *data) {
    printf("\n--- Temperature Monitor ---\n");
    printf("Current Temperature: %.2f°F\n", data->current_temp);
    printf("Max Temperature: %.2f°F\n", data->max_temp);
    printf("Min Temperature: %.2f°F\n", data->min_temp);
    printf("Last Updated: %s", ctime(&data->last_updated));
    printf("--------------------------\n");
}

void check_alert(const TemperatureData *data) {
    if (data->current_temp > TEMP_THRESHOLD) {
        printf("ALERT! Temperature has exceeded %.2f°F!\n", TEMP_THRESHOLD);
    }
}

void monitor_temperature() {
    TemperatureData temperature_data;
    initialize_temperature(&temperature_data);
    
    printf("Initializing Temperature Monitor...\n");
    printf("Monitoring temperatures every %d seconds.\n\n", MONITOR_INTERVAL);
    
    while (1) {
        update_temperature(&temperature_data);
        display_temperature(&temperature_data);
        check_alert(&temperature_data);
        sleep(MONITOR_INTERVAL);
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    monitor_temperature();
    return 0;
}