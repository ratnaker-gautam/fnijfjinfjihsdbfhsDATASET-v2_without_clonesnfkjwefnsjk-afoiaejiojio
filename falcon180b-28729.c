//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

#define MAX_TEMP_SAMPLES 100
#define TEMP_UPDATE_INTERVAL 1000 // 1 second

typedef struct temp_sample {
    time_t timestamp;
    float temperature;
} TempSample;

TempSample temp_samples[MAX_TEMP_SAMPLES];
int temp_sample_count = 0;

float get_average_temperature(int num_samples) {
    float sum = 0;
    for (int i = 0; i < num_samples; i++) {
        sum += temp_samples[i].temperature;
    }
    return sum / num_samples;
}

void update_temperature() {
    float temperature = rand() % 101; // Simulate random temperature between 0 and 100 degrees Celsius
    time_t current_time = time(NULL);
    struct tm* time_info = localtime(&current_time);
    char time_str[20];
    strftime(time_str, 20, "%H:%M:%S", time_info);
    printf("Current temperature: %.2f degrees Celsius (%s)\n", temperature, time_str);

    if (temp_sample_count >= MAX_TEMP_SAMPLES) {
        temp_sample_count = 0;
    }
    temp_samples[temp_sample_count].timestamp = current_time;
    temp_samples[temp_sample_count].temperature = temperature;
    temp_sample_count++;
}

int main() {
    srand(time(NULL));

    while (1) {
        update_temperature();
        sleep(TEMP_UPDATE_INTERVAL);
    }

    return 0;
}