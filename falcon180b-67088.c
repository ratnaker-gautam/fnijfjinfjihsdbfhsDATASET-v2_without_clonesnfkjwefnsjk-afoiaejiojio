//Falcon-180B DATASET v1.0 Category: Error handling ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 100

// Function to check if input is a valid integer
bool is_integer(const char* str) {
    for (int i = 0; i < strlen(str); i++) {
        if (!isdigit(str[i])) {
            return false;
        }
    }
    return true;
}

// Function to calculate the sum of integers in a string
int sum_integers(const char* str) {
    int sum = 0;
    int num;
    char* endptr;
    char* token = strtok(str, " ");
    while (token!= NULL) {
        num = strtol(token, &endptr, 10);
        if (endptr == token) {
            printf("Invalid integer: %s\n", token);
            exit(1);
        }
        sum += num;
        token = strtok(NULL, " ");
    }
    return sum;
}

int main() {
    // Prompt user for input
    printf("Enter a list of integers separated by spaces: ");
    char input[MAX_LINE_LENGTH];
    fgets(input, MAX_LINE_LENGTH, stdin);

    // Check if input is empty
    if (strlen(input) == 0) {
        printf("Error: Empty input\n");
        exit(1);
    }

    // Check if input contains only integers
    int sum = sum_integers(input);
    if (sum == 0) {
        printf("Error: Invalid input\n");
        exit(1);
    }

    // Print the sum of integers
    printf("The sum of integers is: %d\n", sum);
    return 0;
}