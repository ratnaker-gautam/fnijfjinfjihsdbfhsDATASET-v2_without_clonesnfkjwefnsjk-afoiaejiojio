//Gemma-7B DATASET v1.0 Category: Data mining ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_SIZE 100

void main()
{
    int i, j, k, l, n, m, data[MAX_SIZE], freq[MAX_SIZE];
    float avg, stddev;

    // Generating random data
    for (i = 0; i < MAX_SIZE; i++)
    {
        data[i] = rand() % 101;
    }

    // Calculating frequency of each element
    for (i = 0; i < MAX_SIZE; i++)
    {
        freq[data[i]]++;
    }

    // Calculating average and standard deviation
    avg = 0.0;
    stddev = 0.0;
    for (i = 0; i < MAX_SIZE; i++)
    {
        avg += data[i];
        stddev += (data[i] - avg) * (data[i] - avg);
    }
    avg /= MAX_SIZE;
    stddev = sqrt(stddev / MAX_SIZE);

    // Printing results
    printf("Data:**\n");
    for (i = 0; i < MAX_SIZE; i++)
    {
        printf("%d ", data[i]);
    }
    printf("\n");

    printf("Frequency:**\n");
    for (i = 0; i < 101; i++)
    {
        printf("%d: %d ", i, freq[i]);
    }
    printf("\n");

    printf("Average: %.2f\n", avg);
    printf("Standard deviation: %.2f\n", stddev);

    return 0;
}