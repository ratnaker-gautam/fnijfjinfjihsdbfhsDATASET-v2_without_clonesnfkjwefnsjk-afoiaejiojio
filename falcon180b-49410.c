//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENSORS 10
#define MAX_SAMPLES 100

struct sensor {
    char name[20];
    float temperature;
};

struct sample {
    int time;
    float temperature;
};

int num_sensors = 0;
struct sensor sensors[MAX_SENSORS];
int num_samples = 0;
struct sample samples[MAX_SAMPLES];

void add_sensor(char* name) {
    if (num_sensors >= MAX_SENSORS) {
        printf("Error: Maximum number of sensors reached.\n");
        return;
    }

    strcpy(sensors[num_sensors].name, name);
    num_sensors++;
}

void add_sample(int time, float temperature) {
    if (num_samples >= MAX_SAMPLES) {
        printf("Error: Maximum number of samples reached.\n");
        return;
    }

    samples[num_samples].time = time;
    samples[num_samples].temperature = temperature;
    num_samples++;
}

void print_sensors() {
    printf("Sensors:\n");
    for (int i = 0; i < num_sensors; i++) {
        printf("%s\n", sensors[i].name);
    }
}

void print_samples() {
    printf("Samples:\n");
    for (int i = 0; i < num_samples; i++) {
        printf("%d seconds: %.2f C\n", samples[i].time, samples[i].temperature);
    }
}

int main() {
    add_sensor("CPU");
    add_sensor("GPU");

    for (int i = 0; i < 100; i++) {
        add_sample(i, (float)i * 0.1);
    }

    print_sensors();
    print_samples();

    return 0;
}