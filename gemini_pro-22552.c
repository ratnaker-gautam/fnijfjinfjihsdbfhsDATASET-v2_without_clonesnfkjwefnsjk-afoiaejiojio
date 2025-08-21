//GEMINI-pro DATASET v1.0 Category: User Input Sanitizer ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 100
#define MAX_DISTRIBUTION_SIZE 10

struct distribution {
    char input[MAX_INPUT_SIZE];
    int count;
};

void print_distribution(struct distribution *distribution, int size) {
    for (int i = 0; i < size; i++) {
        printf("%s: %d\n", distribution[i].input, distribution[i].count);
    }
}

int main() {
    char input[MAX_INPUT_SIZE];
    struct distribution distribution[MAX_DISTRIBUTION_SIZE];
    int distribution_size = 0;

    while (1) {
        printf("Enter a string (or \"quit\" to quit): ");
        fgets(input, MAX_INPUT_SIZE, stdin);

        // Check if the user entered "quit"
        if (strcmp(input, "quit\n") == 0) {
            break;
        }

        // Find the distribution for the input
        int found = 0;
        for (int i = 0; i < distribution_size; i++) {
            if (strcmp(input, distribution[i].input) == 0) {
                distribution[i].count++;
                found = 1;
                break;
            }
        }

        // If the distribution was not found, add it to the distribution
        if (!found) {
            strcpy(distribution[distribution_size].input, input);
            distribution[distribution_size].count = 1;
            distribution_size++;
        }
    }

    // Print the distribution
    print_distribution(distribution, distribution_size);

    return 0;
}