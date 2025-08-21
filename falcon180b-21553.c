//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TEMPERATURES 1000

typedef struct {
    int temperature;
    time_t timestamp;
} Temperature;

Temperature temperatures[MAX_TEMPERATURES];
int temperature_count = 0;

void add_temperature(int temp) {
    if (temperature_count >= MAX_TEMPERATURES) {
        printf("Error: Maximum temperature count reached.\n");
        return;
    }

    temperatures[temperature_count].temperature = temp;
    temperatures[temperature_count].timestamp = time(NULL);
    temperature_count++;
}

void print_temperatures() {
    printf("Temperature History:\n");
    printf("--------------------\n");

    for (int i = 0; i < temperature_count; i++) {
        printf("%d degrees Celsius at %s\n", temperatures[i].temperature, ctime(&temperatures[i].timestamp));
    }
}

void print_average_temperature() {
    int total_temperature = 0;

    for (int i = 0; i < temperature_count; i++) {
        total_temperature += temperatures[i].temperature;
    }

    double average_temperature = (double) total_temperature / temperature_count;

    printf("Average temperature: %.2f degrees Celsius\n", average_temperature);
}

int main() {
    add_temperature(25);
    add_temperature(28);
    add_temperature(20);
    add_temperature(30);
    add_temperature(22);

    print_temperatures();

    print_average_temperature();

    return 0;
}