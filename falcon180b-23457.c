//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>

#define MAX_TEMPERATURE_SAMPLES 1000
#define SAMPLE_INTERVAL_SECONDS 5

struct temperature_sample {
    time_t timestamp;
    float temperature;
};

void log_temperature(float temperature) {
    struct temperature_sample sample = {
       .timestamp = time(NULL),
       .temperature = temperature,
    };

    FILE *log_file = fopen("temperature_log.txt", "a");
    if (log_file == NULL) {
        printf("Error opening log file.\n");
        exit(1);
    }

    fprintf(log_file, "%ld,%.2f\n", sample.timestamp, sample.temperature);
    fclose(log_file);

    printf("Logged temperature: %.2f°C\n", temperature);
}

int main() {
    srand(time(NULL));

    float temperature_range = 20.0f;
    float temperature_min = 10.0f + temperature_range * (rand() % 100) / 100;
    float temperature_max = temperature_min + temperature_range;

    printf("Temperature range: %.2f°C to %.2f°C\n", temperature_min, temperature_max);

    while (1) {
        float temperature = temperature_min + (temperature_max - temperature_min) * rand() / RAND_MAX;
        log_temperature(temperature);

        usleep(SAMPLE_INTERVAL_SECONDS * 1000000);

        if (getchar() == 'q') {
            break;
        }
    }

    return 0;
}