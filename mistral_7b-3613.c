//MISTRAL-7B DATASET v1.0 Category: Digital signal processing ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 1024 // Length of input signal and moving average filter
#define FILTER_LENGTH 10 // Length of moving average filter

float input_signal[N];
float filter_coeffs[FILTER_LENGTH];
float moving_average[N];

void generate_random_signal(float *signal)
{
    srand(time(NULL));

    for (int i = 0; i < N; i++)
    {
        signal[i] = (float)rand() / RAND_MAX * 5.0 - 2.5;
    }
}

void initialize_moving_average_filter(float *coeffs)
{
    for (int i = 0; i < FILTER_LENGTH / 2 + 1; i++)
    {
        coeffs[i] = 1.0 / (FILTER_LENGTH + 1);
    }
}

void moving_average_filter(float *input, float *output, float *coeffs)
{
    for (int i = 0; i < N; i++)
    {
        float sum = 0.0;

        for (int j = 0; j < FILTER_LENGTH; j++)
        {
            sum += input[i - j] * coeffs[j];
        }

        output[i] = sum;
    }
}

int main()
{
    clock_t start_time, end_time;

    start_time = clock();

    generate_random_signal(input_signal);

    // Initialize moving average filter coefficients
    initialize_moving_average_filter(filter_coeffs);

    // Apply moving average filter to input signal
    moving_average_filter(input_signal, moving_average, filter_coeffs);

    printf("\nMoving Average Filter Output:\n");
    for (int i = 0; i < N; i++)
    {
        printf("%.2f ", moving_average[i]);
    }
    printf("\n");

    end_time = clock();

    printf("\nElapsed time: %.6f ms", (double)(end_time - start_time) / CLOCKS_PER_SEC * 1000.0);

    return 0;
}