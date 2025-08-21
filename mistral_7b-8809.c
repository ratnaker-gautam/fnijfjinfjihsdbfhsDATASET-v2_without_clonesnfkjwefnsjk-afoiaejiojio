//MISTRAL-7B DATASET v1.0 Category: Pattern printing ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100

void print_stats(int *arr) {
    int sum = 0, min = arr[0], max = arr[0];
    double avg, variance, std_dev;
    int i;

    for (i = 0; i < N; i++) {
        sum += arr[i];

        if (arr[i] < min)
            min = arr[i];

        if (arr[i] > max)
            max = arr[i];
    }

    avg = (double) sum / N;
    variance = 0;

    for (i = 0; i < N; i++)
        variance += pow(arr[i] - avg, 2);

    std_dev = sqrt(variance / N);

    printf("\nStatistical Report:\n");
    printf("----------------------\n");
    printf("Minimum: %d\n", min);
    printf("Maximum: %d\n", max);
    printf("Sum: %d\n", sum);
    printf("Average: %.2f\n", avg);
    printf("Variance: %.2f\n", variance);
    printf("Standard Deviation: %.2f\n", std_dev);
}

int main() {
    int arr[N];
    int i;
    srand(time(NULL));

    for (i = 0; i < N; i++) {
        arr[i] = rand() % 101;
        printf("%3d ", arr[i]);
    }

    printf("\n");
    print_stats(arr);

    return 0;
}