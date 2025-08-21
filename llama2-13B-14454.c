//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAGIC_NUMBER 42

void math_exercise(int *nums, int n) {
    int i, j, k, sum = 0;
    double avg, max_avg = -1, min_avg = 1;
    char grade = 'C';

    // Exercise 1: Sum of two numbers
    for (i = 0; i < n; i++) {
        sum += nums[i];
    }
    printf("The sum of the two numbers is: %d\n", sum);

    // Exercise 2: Average of two numbers
    for (i = 0; i < n; i++) {
        sum += nums[i];
    }
    avg = (double)sum / n;
    printf("The average of the two numbers is: %f\n", avg);

    // Exercise 3: Maximum average
    for (i = 0; i < n; i++) {
        sum += nums[i];
    }
    max_avg = avg;
    for (j = 0; j < n; j++) {
        sum += nums[j];
        avg = (double)sum / (i + j);
        if (avg > max_avg) {
            max_avg = avg;
        }
    }
    printf("The maximum average is: %f\n", max_avg);

    // Exercise 4: Minimum average
    for (i = 0; i < n; i++) {
        sum += nums[i];
    }
    min_avg = avg;
    for (j = 0; j < n; j++) {
        sum += nums[j];
        avg = (double)sum / (i + j);
        if (avg < min_avg) {
            min_avg = avg;
        }
    }
    printf("The minimum average is: %f\n", min_avg);

    // Exercise 5: Grade based on average
    if (avg >= 90) {
        grade = 'A';
    } else if (avg >= 80) {
        grade = 'B';
    } else if (avg >= 70) {
        grade = 'C';
    } else {
        grade = 'D';
    }
    printf("Your grade is: %c\n", grade);
}

int main() {
    int nums[] = {1, 2, 3, 4, 5};
    int n = sizeof(nums) / sizeof(nums[0]);

    math_exercise(nums, n);

    return 0;
}