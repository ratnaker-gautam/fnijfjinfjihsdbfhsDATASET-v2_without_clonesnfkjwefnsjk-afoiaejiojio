//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_TEMP_SAMPLES 100
#define SAMPLE_INTERVAL_MS 1000

double temp_samples[MAX_TEMP_SAMPLES];
int temp_sample_index = 0;

void read_temperature() {
    FILE *fp;
    char line[100];
    fp = fopen("/sys/class/thermal/thermal_zone0/temp", "r");
    if (fp == NULL) {
        printf("Can't open temperature file\n");
        exit(1);
    }
    fgets(line, sizeof(line), fp);
    fclose(fp);
    temp_samples[temp_sample_index++] = atof(line);
    if (temp_sample_index >= MAX_TEMP_SAMPLES) {
        temp_sample_index = 0;
    }
}

void print_average_temperature() {
    double sum = 0;
    int count = 0;
    for (int i = 0; i < MAX_TEMP_SAMPLES; i++) {
        if (temp_samples[i]!= 0) {
            sum += temp_samples[i];
            count++;
        }
    }
    double average_temp = sum / count;
    printf("Average temperature: %.2f C\n", average_temp);
}

void main() {
    srand(time(NULL));
    for (int i = 0; i < MAX_TEMP_SAMPLES; i++) {
        temp_samples[i] = rand() % 100;
    }
    while (1) {
        read_temperature();
        usleep(SAMPLE_INTERVAL_MS * 1000);
        print_average_temperature();
    }
}