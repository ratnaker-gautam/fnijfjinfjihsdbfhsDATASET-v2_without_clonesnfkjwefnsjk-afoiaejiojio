//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: careful
#include <stdio.h>
#include <math.h>

int main() {
    int num_inputs;
    double sum, product, average, standard_deviation;
    double numbers[5];

    // Exercise 1: Evaluate the expression (3x^2 + 5x - 2) / (x + 2) for x = 2
    num_inputs = 1;
    sum = 0;
    product = 1;
    average = 0;
    standard_deviation = 0;
    numbers[0] = 2;
    sum = (3 * numbers[0] * numbers[0]) + (5 * numbers[0]) - 2;
    product = (numbers[0] + 2);
    average = sum / product;
    standard_deviation = sqrt(((sum * sum) / (product * product)) - (average * average));
    printf("Evaluation of (3x^2 + 5x - 2) / (x + 2) for x = 2: \n");
    printf("Sum: %f\n", sum);
    printf("Product: %f\n", product);
    printf("Average: %f\n", average);
    printf("Standard Deviation: %f\n", standard_deviation);

    // Exercise 2: Find the maximum and minimum values of the function f(x) = x^2 - 4x + 3 for x >= 0
    num_inputs = 5;
    sum = 0;
    product = 1;
    average = 0;
    standard_deviation = 0;
    for (int i = 0; i < num_inputs; i++) {
        numbers[i] = i + 1;
        sum += numbers[i] * numbers[i];
        product *= numbers[i];
        average += numbers[i];
    }
    average /= num_inputs;
    standard_deviation = sqrt(((sum * sum) / (product * product)) - (average * average));
    for (int i = 0; i < num_inputs; i++) {
        if (sum - (2 * average) + 3 >= 0) {
            printf("Minimum value: %f\n", sum - (2 * average) + 3);
            break;
        }
        sum -= 2 * average;
    }
    for (int i = num_inputs - 1; i >= 0; i--) {
        if (sum - (2 * average) + 3 >= 0) {
            printf("Maximum value: %f\n", sum - (2 * average) + 3);
            break;
        }
        sum -= 2 * average;
    }

    return 0;
}