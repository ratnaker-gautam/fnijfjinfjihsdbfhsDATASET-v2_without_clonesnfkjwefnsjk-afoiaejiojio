//GPT-4o-mini DATASET v1.0 Category: Error handling ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define MAX_INPUT_SIZE 100
#define MAX_NUMBERS 50

void handleError(const char *msg) {
    fprintf(stderr, "Error: %s. ", msg);
    fprintf(stderr, "Error number: %d. ", errno);
    perror("System error");
    exit(EXIT_FAILURE);
}

void readNumbers(int *numbers, int *count) {
    char input[MAX_INPUT_SIZE];
    printf("Enter up to %d integers, separated by spaces (end with 'done'): ", MAX_NUMBERS);
    
    while (1) {
        if (fgets(input, sizeof(input), stdin) == NULL) {
            handleError("Failed to read input");
        }
        
        // Check for end condition
        if (strstr(input, "done") != NULL) {
            break;
        }
        
        char *token = strtok(input, " ");
        while (token != NULL) {
            if (*count >= MAX_NUMBERS) {
                handleError("Exceeded maximum number of inputs");
            }
            char *endptr;
            long val = strtol(token, &endptr, 10);
            if (endptr == token) {
                fprintf(stderr, "Invalid input '%s'. Please enter integers.\n", token);
            } else {
                numbers[(*count)++] = (int)val;
            }
            token = strtok(NULL, " ");
        }
    }
}

void printNumbers(const int *numbers, int count) {
    printf("You've entered the following numbers:\n");
    for (int i = 0; i < count; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n");
}

void sortNumbers(int *numbers, int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (numbers[j] > numbers[j + 1]) {
                int temp = numbers[j];
                numbers[j] = numbers[j + 1];
                numbers[j + 1] = temp;
            }
        }
    }
}

void calculateStatistics(const int *numbers, int count) {
    if (count == 0) {
        handleError("Cannot calculate statistics for zero numbers");
    }
    
    int sum = 0, min = numbers[0], max = numbers[0];
    for (int i = 0; i < count; i++) {
        sum += numbers[i];
        if (numbers[i] < min) min = numbers[i];
        if (numbers[i] > max) max = numbers[i];
    }
    
    double average = (double)sum / count;
    printf("Statistics:\n");
    printf(" - Sum: %d\n", sum);
    printf(" - Average: %.2f\n", average);
    printf(" - Min: %d\n", min);
    printf(" - Max: %d\n", max);
}

int main() {
    int numbers[MAX_NUMBERS];
    int count = 0;

    readNumbers(numbers, &count);
    printNumbers(numbers, count);
    
    sortNumbers(numbers, count);
    printf("Sorted numbers:\n");
    printNumbers(numbers, count);
    
    calculateStatistics(numbers, count);

    return EXIT_SUCCESS;
}