//MISTRAL-7B DATASET v1.0 Category: Temperature monitor ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define SENSOR_PIN 0
#define THERMISTOR_NO 102500
#define BETA 3975

typedef struct {
    float temperature;
    char status[10];
} TemperatureData;

void get_temperature(TemperatureData *data) {
    int sensor_value = 0;
    float temperature = 0;

    // Read sensor value
    if (1 != scanf("%d", &sensor_value)) {
        strcpy(data->status, "Error reading sensor value.");
        return;
    }

    // Calculate temperature
    temperature = 1.0 / (1.0 / (3.3 * sensor_value / 1024.0) + 1.0 / (25.0 + 273.15));
    temperature = 1.0 / temperature - 1.0 / (25.0 + 273.15);
    temperature *= 100.0;

    data->temperature = temperature;
    strcpy(data->status, "Temperature: ");
    sprintf(data->status + strlen(data->status), "%.2f°C", data->temperature);
}

int main() {
    TemperatureData data = { 0 };

    while (1) {
        get_temperature(&data);
        printf("%s\n", data.status);
        delay(5000); // Wait for 5 seconds before taking next reading
    }

    return 0;
}

// Delay function implementation using busy wait (for illustration purposes)
void delay(unsigned int ms) {
    unsigned int i, j;

    for (i = 0; i < ms; i++) {
        for (j = 0; j < 5000; j++); // Wait for 5ms
    }
}