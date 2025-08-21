//Falcon-180B DATASET v1.0 Category: User Input Sanitizer ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

// Function to sanitize user input
void sanitize_input(char* input) {
    int i = 0;
    while (i < strlen(input)) {
        if (!isalnum(input[i])) {
            input[i] = '\0';
        }
        i++;
    }
}

// Function to check if input is a valid integer
int is_valid_integer(char* input) {
    int i = 0;
    while (i < strlen(input)) {
        if (!isdigit(input[i])) {
            return 0;
        }
        i++;
    }
    return 1;
}

// Function to check if input is a valid float
int is_valid_float(char* input) {
    int i = 0;
    while (i < strlen(input)) {
        if (!isdigit(input[i]) && input[i]!= '.') {
            return 0;
        }
        i++;
    }
    return 1;
}

int main() {
    char input[MAX_LENGTH];

    printf("Welcome to the Happy Input Sanitizer!\n");

    // Sanitize user input
    printf("Please enter your name: ");
    fgets(input, MAX_LENGTH, stdin);
    sanitize_input(input);
    printf("Hello, %s! Nice to meet you!\n", input);

    // Check if input is a valid integer
    printf("Please enter an integer: ");
    fgets(input, MAX_LENGTH, stdin);
    if (is_valid_integer(input)) {
        printf("You entered the integer: %s\n", input);
    } else {
        printf("Invalid input. Please enter a valid integer.\n");
    }

    // Check if input is a valid float
    printf("Please enter a float: ");
    fgets(input, MAX_LENGTH, stdin);
    if (is_valid_float(input)) {
        printf("You entered the float: %s\n", input);
    } else {
        printf("Invalid input. Please enter a valid float.\n");
    }

    return 0;
}