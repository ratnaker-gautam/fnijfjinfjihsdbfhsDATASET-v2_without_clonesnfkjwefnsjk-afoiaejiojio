//Falcon-180B DATASET v1.0 Category: Error handling ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>

// Custom error codes
#define ERR_MEMORY_ALLOCATION 1
#define ERR_INVALID_ARGUMENT 2
#define ERR_FILE_NOT_FOUND 3
#define ERR_INVALID_OPERATION 4

// Custom error handling function
void handle_error(int error_code) {
    switch(error_code) {
        case ERR_MEMORY_ALLOCATION:
            printf("Error: Failed to allocate memory.\n");
            break;
        case ERR_INVALID_ARGUMENT:
            printf("Error: Invalid argument passed.\n");
            break;
        case ERR_FILE_NOT_FOUND:
            printf("Error: File not found.\n");
            break;
        case ERR_INVALID_OPERATION:
            printf("Error: Invalid operation performed.\n");
            break;
        default:
            printf("Error: Unknown error occurred.\n");
            break;
    }
    exit(1);
}

// Function to perform some operation
void do_something(int arg1, char* arg2) {
    if(arg1 <= 0) {
        handle_error(ERR_INVALID_ARGUMENT);
    } else if(arg2 == NULL) {
        handle_error(ERR_INVALID_ARGUMENT);
    } else {
        printf("Operation performed successfully.\n");
    }
}

// Main function
int main() {
    int arg1 = -5; // Invalid argument
    char* arg2 = NULL; // Invalid argument

    // Perform operation with invalid arguments
    do_something(arg1, arg2);

    return 0;
}