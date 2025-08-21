//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define PI 3.14159

typedef struct {
    float temperature;
    time_t timestamp;
} temperature_data;

void read_temperature(float *temperature) {
    // Read the temperature from a sensor or a file
    *temperature = rand() % 100;
}

void print_temperature_data(temperature_data data) {
    printf("Temperature: %.2f\n", data.temperature);
    printf("Timestamp: %s\n", ctime(&data.timestamp));
}

void save_temperature_data(temperature_data data) {
    // Save the temperature data to a file or a database
    FILE *file = fopen("temperature_data.txt", "a");
    fprintf(file, "%.2f,%ld\n", data.temperature, data.timestamp);
    fclose(file);
}

int main() {
    srand(time(NULL));

    temperature_data current_data;
    temperature_data previous_data;

    while (1) {
        read_temperature(&current_data.temperature);
        current_data.timestamp = time(NULL);

        if (previous_data.timestamp!= 0) {
            float temperature_change = current_data.temperature - previous_data.temperature;
            printf("Temperature change: %.2f\n", temperature_change);
        }

        print_temperature_data(current_data);
        save_temperature_data(current_data);

        previous_data = current_data;

        sleep(5);
    }

    return 0;
}