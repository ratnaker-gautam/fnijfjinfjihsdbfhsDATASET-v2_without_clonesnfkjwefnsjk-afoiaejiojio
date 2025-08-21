//LLAMA2-13B DATASET v1.0 Category: Error handling ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define MAX_LENGTH 1024

// Error handling function prototypes
void handle_error(const char *message);
void handle_out_of_range(const char *message);

int main() {
    // Declare variables
    int age;
    char name[MAX_LENGTH];

    // Initialize variables
    age = -1;
    strcpy(name, "");

    // Error handling examples

    // Example 1: Divide by zero
    if (age == 0) {
        handle_error("Division by zero is not allowed!");
    }

    // Example 2: Out of range value
    if (age > 120) {
        handle_out_of_range("Age must be between 1 and 120, inclusive!");
    }

    // Example 3: NULL pointer
    if (name == NULL) {
        handle_error("Invalid name string!");
    }

    // Example 4: Buffer overflow
    if (strlen(name) > MAX_LENGTH) {
        handle_out_of_range("Name string too long!");
    }

    // Code that may cause errors
    age = 10;
    strcpy(name, "John Doe");

    // Print the result
    printf("Age: %d, Name: %s\n", age, name);

    return 0;
}

// Error handling functions
void handle_error(const char *message) {
    fprintf(stderr, "%s\n", message);
    exit(1);
}

void handle_out_of_range(const char *message) {
    fprintf(stderr, "%s\n", message);
    exit(2);
}