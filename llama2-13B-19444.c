//LLAMA2-13B DATASET v1.0 Category: Error handling ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define MAX_NAME_LENGTH 256
#define MAX_AGE 100

// Function to get user input
int get_user_input(const char* prompt, int* result) {
    char buffer[256];
    printf("%s", prompt);
    fgets(buffer, 256, stdin);
    *result = atoi(buffer);
    return 0;
}

// Function to check if input is valid
int validate_input(int age) {
    if (age < 0 || age > MAX_AGE) {
        printf("Error: Age must be between 0 and %d\n", MAX_AGE);
        return 1;
    }
    return 0;
}

// Function to print a message
void print_message(const char* message) {
    printf("%s\n", message);
}

int main() {
    int age;

    // Get user input for age
    if (get_user_input("Enter your age: ", &age) != 0) {
        return 1;
    }

    // Check if input is valid
    if (validate_input(age) != 0) {
        return 1;
    }

    // Print a message
    print_message("Hello, your age is: ");
    printf("%d\n", age);

    return 0;
}