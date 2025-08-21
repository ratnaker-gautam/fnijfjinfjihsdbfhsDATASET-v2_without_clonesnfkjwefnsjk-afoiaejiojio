//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEMPERATURES 100
#define THERMISTOR_COEFFICIENT 0.1
#define TEMPERATURE_MIN -40.0
#define TEMPERATURE_MAX 125.0
#define TEMPERATURE_INCREMENT 0.1

typedef struct {
    double temperature;
    time_t timestamp;
} Temperature;

int main() {
    int i;
    Temperature temperatures[MAX_TEMPERATURES];
    double temperature;
    time_t now;

    time(&now);
    srand(now);

    for (i = 0; i < MAX_TEMPERATURES; i++) {
        temperature = TEMPERATURE_MIN + (double) rand() / RAND_MAX * (TEMPERATURE_MAX - TEMPERATURE_MIN);
        temperatures[i].temperature = temperature;
        temperatures[i].timestamp = now;
    }

    printf("Initial temperatures:\n");
    for (i = 0; i < MAX_TEMPERATURES; i++) {
        printf("%d. %lf\n", i + 1, temperatures[i].temperature);
    }

    for (i = 0; i < MAX_TEMPERATURES; i++) {
        if (temperatures[i].temperature < TEMPERATURE_MIN) {
            temperatures[i].temperature = TEMPERATURE_MIN;
        } else if (temperatures[i].temperature > TEMPERATURE_MAX) {
            temperatures[i].temperature = TEMPERATURE_MAX;
        }
    }

    printf("\nTemperatures after normalization:\n");
    for (i = 0; i < MAX_TEMPERATURES; i++) {
        printf("%d. %lf\n", i + 1, temperatures[i].temperature);
    }

    return 0;
}