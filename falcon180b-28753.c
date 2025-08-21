//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MAX_SAMPLES 100
#define MAX_THRESHOLDS 10
#define MAX_THRESHOLD_VALUE 100

typedef struct {
    double value;
    int id;
} Threshold;

typedef struct {
    int count;
    Threshold thresholds[MAX_THRESHOLDS];
} Sample;

void init_sample(Sample *sample) {
    sample->count = 0;
    for (int i = 0; i < MAX_THRESHOLDS; i++) {
        sample->thresholds[i].value = 0;
        sample->thresholds[i].id = 0;
    }
}

void add_threshold(Sample *sample, double value, int id) {
    for (int i = 0; i < MAX_THRESHOLDS && sample->thresholds[i].id!= 0; i++) {
        if (sample->thresholds[i].value == value) {
            sample->thresholds[i].id = id;
            return;
        }
    }
    if (sample->count < MAX_THRESHOLDS) {
        sample->thresholds[sample->count].value = value;
        sample->thresholds[sample->count].id = id;
        sample->count++;
    }
}

double get_average(double values[], int count) {
    double sum = 0;
    for (int i = 0; i < count; i++) {
        sum += values[i];
    }
    return sum / count;
}

void print_sample(Sample *sample) {
    printf("Sample:\n");
    printf("Count: %d\n", sample->count);
    for (int i = 0; i < MAX_THRESHOLDS && sample->thresholds[i].id!= 0; i++) {
        printf("Threshold %d: Value = %.2f, ID = %d\n", i + 1, sample->thresholds[i].value, sample->thresholds[i].id);
    }
}

int main() {
    int num_samples = 10;
    Sample samples[num_samples];

    for (int i = 0; i < num_samples; i++) {
        init_sample(&samples[i]);
    }

    double values[MAX_SAMPLES] = {0};
    int current_sample = 0;

    while (1) {
        double value = rand() % 100;
        printf("Value: %.2f\n", value);

        for (int i = 0; i < num_samples; i++) {
            add_threshold(&samples[i], value, i + 1);
        }

        for (int i = 0; i < num_samples; i++) {
            print_sample(&samples[i]);
        }

        double average = get_average(values, current_sample);
        printf("Average: %.2f\n", average);

        if (current_sample >= MAX_SAMPLES - 1) {
            current_sample = 0;
        } else {
            current_sample++;
        }

        for (int i = 0; i < MAX_SAMPLES; i++) {
            values[i] = values[i + 1];
        }

        sleep(1);
    }

    return 0;
}