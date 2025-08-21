//GPT-4o-mini DATASET v1.0 Category: Arithmetic ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBERS 50

void generate_random_numbers(int numbers[], int size) {
    for (int i = 0; i < size; i++) {
        numbers[i] = rand() % 100; // Random numbers between 0 and 99
    }
}

void display_numbers(int numbers[], int size) {
    printf("Generated Numbers: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n");
}

int calculate_sum(int numbers[], int size) {
    int sum = 0;
    for (int i = 0; i < size; i++) {
        sum += numbers[i];
    }
    return sum;
}

float calculate_average(int sum, int size) {
    return (float)sum / size;
}

int find_max(int numbers[], int size) {
    int max = numbers[0];
    for (int i = 1; i < size; i++) {
        if (numbers[i] > max) {
            max = numbers[i];
        }
    }
    return max;
}

int find_min(int numbers[], int size) {
    int min = numbers[0];
    for (int i = 1; i < size; i++) {
        if (numbers[i] < min) {
            min = numbers[i];
        }
    }
    return min;
}

void display_summary(int sum, float average, int max, int min) {
    printf("Summary:\n");
    printf("Sum: %d\n", sum);
    printf("Average: %.2f\n", average);
    printf("Max Value: %d\n", max);
    printf("Min Value: %d\n", min);
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    
    int numbers[MAX_NUMBERS];
    int size = 20; // Number of random numbers to generate

    generate_random_numbers(numbers, size);
    display_numbers(numbers, size);

    int sum = calculate_sum(numbers, size);
    float average = calculate_average(sum, size);
    int max = find_max(numbers, size);
    int min = find_min(numbers, size);

    display_summary(sum, average, max, min);

    return 0;
}