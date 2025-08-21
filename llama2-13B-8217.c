//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NUMBER 100000
#define MIN_NUMBER -100000

// Function to calculate the arithmetic mean of two numbers
float mean(float num1, float num2) {
    return (num1 + num2) / 2;
}

// Function to calculate the arithmetic median of three numbers
float median(float num1, float num2, float num3) {
    if (num1 > num2 && num1 > num3) {
        return num1;
    } else if (num2 > num1 && num2 > num3) {
        return num2;
    } else {
        return num3;
    }
}

// Function to calculate the arithmetic mode of a list of numbers
float mode(float numbers[], int size) {
    int most_frequent = 0;
    float most_frequent_value = numbers[0];
    int count = 0;

    for (int i = 1; i < size; i++) {
        if (numbers[i] == most_frequent_value) {
            count++;
        } else {
            most_frequent = i;
            most_frequent_value = numbers[i];
            count = 1;
        }
    }

    return most_frequent_value;
}

int main() {
    srand(time(NULL));

    // Generate a list of 10 random numbers between -100000 and 100000
    float numbers[10] = {
        (float)rand() / RAND_MAX * (MAX_NUMBER - MIN_NUMBER) + MIN_NUMBER,
        (float)rand() / RAND_MAX * (MAX_NUMBER - MIN_NUMBER) + MIN_NUMBER,
        (float)rand() / RAND_MAX * (MAX_NUMBER - MIN_NUMBER) + MIN_NUMBER,
        (float)rand() / RAND_MAX * (MAX_NUMBER - MIN_NUMBER) + MIN_NUMBER,
        (float)rand() / RAND_MAX * (MAX_NUMBER - MIN_NUMBER) + MIN_NUMBER,
        (float)rand() / RAND_MAX * (MAX_NUMBER - MIN_NUMBER) + MIN_NUMBER,
        (float)rand() / RAND_MAX * (MAX_NUMBER - MIN_NUMBER) + MIN_NUMBER,
        (float)rand() / RAND_MAX * (MAX_NUMBER - MIN_NUMBER) + MIN_NUMBER,
        (float)rand() / RAND_MAX * (MAX_NUMBER - MIN_NUMBER) + MIN_NUMBER,
        (float)rand() / RAND_MAX * (MAX_NUMBER - MIN_NUMBER) + MIN_NUMBER
    };

    // Calculate the arithmetic mean, median, and mode of the list
    float mean_value = mean(numbers[0], numbers[1]);
    float median_value = median(numbers[0], numbers[1], numbers[2]);
    float mode_value = mode(numbers, 10);

    printf("Arithmetic mean: %.2f\n", mean_value);
    printf("Arithmetic median: %.2f\n", median_value);
    printf("Arithmetic mode: %.2f\n", mode_value);

    return 0;
}