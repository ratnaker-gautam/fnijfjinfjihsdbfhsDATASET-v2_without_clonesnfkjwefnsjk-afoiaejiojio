//MISTRAL-7B DATASET v1.0 Category: Digital signal processing ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#define N 10
#define SAMPLE_RATE 10000

float data[N];
float moving_avg[N];
float sum = 0.0;
int index = 0;

void read_data() {
    FILE *fp;
    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < N; i++) {
        fscanf(fp, "%f", &data[i]);
    }
    fclose(fp);
}

void moving_average() {
    for (int i = 0; i < N; i++) {
        sum += data[i];
        moving_avg[i] = sum / (N + 1);
        sum -= data[index++];
    }
}

int main() {
    read_data();
    moving_average();

    printf("Moving Average:\n");
    for (int i = 0; i < N; i++) {
        printf("%.2f ", moving_avg[i]);
    }
    printf("\n");

    float sampling_time = 1.0 / SAMPLE_RATE;
    float time_stamp;

    for (int i = 0; i < N; i++) {
        time_stamp = i * sampling_time;
        printf("Time: %.2fs Data: %.2f Moving Average: %.2f\n", time_stamp, data[i], moving_avg[i]);
    }

    return 0;
}