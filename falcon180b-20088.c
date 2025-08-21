//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

#define MAX_TEMPERATURES 1000

typedef struct {
    time_t timestamp;
    double temperature;
} Temperature;

Temperature temperatures[MAX_TEMPERATURES];
int temperature_count = 0;

void add_temperature(double temp) {
    if (temperature_count >= MAX_TEMPERATURES) {
        printf("Error: Temperature buffer is full.\n");
        return;
    }

    time_t now = time(NULL);
    temperatures[temperature_count].timestamp = now;
    temperatures[temperature_count].temperature = temp;
    temperature_count++;
}

void print_temperatures() {
    if (temperature_count == 0) {
        printf("No temperatures recorded.\n");
        return;
    }

    printf("Temperature log:\n");
    printf("-----------------\n");
    printf("Time\tTemperature\n");

    for (int i = 0; i < temperature_count; i++) {
        printf("%s\t%.2f\n", ctime(&temperatures[i].timestamp), temperatures[i].temperature);
    }
}

int main() {
    add_temperature(20.5);
    add_temperature(21.0);
    add_temperature(21.5);

    print_temperatures();

    return 0;
}