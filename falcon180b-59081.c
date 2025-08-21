//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TEMPERATURES 100
#define TEMPERATURE_INTERVAL 10

struct temperature {
    time_t timestamp;
    float temperature;
};

void log_temperature(float temperature) {
    struct temperature *temperature_buffer;
    temperature_buffer = (struct temperature *) malloc(MAX_TEMPERATURES * sizeof(struct temperature));

    if(temperature_buffer!= NULL) {
        time_t current_time = time(NULL);
        temperature_buffer[0].timestamp = current_time;
        temperature_buffer[0].temperature = temperature;

        int temperature_count = 1;

        while(temperature_count < MAX_TEMPERATURES) {
            sleep(TEMPERATURE_INTERVAL);

            current_time = time(NULL);
            temperature_buffer[temperature_count].timestamp = current_time;
            temperature_buffer[temperature_count].temperature = temperature;

            temperature_count++;
        }

        for(int i = 0; i < temperature_count; i++) {
            printf("Temperature recorded at %s: %.2f\n", ctime(&temperature_buffer[i].timestamp), temperature_buffer[i].temperature);
        }

        free(temperature_buffer);
    }
    else {
        printf("Memory allocation error.\n");
    }
}

int main() {
    float temperature = 25.5;

    log_temperature(temperature);

    return 0;
}