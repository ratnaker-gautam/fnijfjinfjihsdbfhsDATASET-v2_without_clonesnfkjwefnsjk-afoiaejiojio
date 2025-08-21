//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TEMPERATURES 100
#define TEMP_FILE "temperatures.txt"

typedef struct {
    time_t timestamp;
    float temperature;
} Temperature;

Temperature temperatures[MAX_TEMPERATURES];
int temperature_count = 0;

void log_temperature(float temp) {
    if (temperature_count >= MAX_TEMPERATURES) {
        printf("Error: Temperature log is full.\n");
        return;
    }

    temperatures[temperature_count].timestamp = time(NULL);
    temperatures[temperature_count].temperature = temp;
    temperature_count++;

    FILE *file = fopen(TEMP_FILE, "a");
    if (file == NULL) {
        printf("Error: Could not open temperature log file.\n");
        return;
    }

    fprintf(file, "%ld,%.2f\n", temperatures[temperature_count - 1].timestamp, temperatures[temperature_count - 1].temperature);
    fclose(file);

    printf("Temperature logged: %.2f\n", temp);
}

void print_temperatures() {
    if (temperature_count == 0) {
        printf("No temperatures logged.\n");
        return;
    }

    printf("Temperature log:\n");
    for (int i = 0; i < temperature_count; i++) {
        printf("%ld, %.2f\n", temperatures[i].timestamp, temperatures[i].temperature);
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        float temp = rand() % 101;
        temp /= 100;
        log_temperature(temp);
        sleep(1);
    }

    print_temperatures();

    return 0;
}