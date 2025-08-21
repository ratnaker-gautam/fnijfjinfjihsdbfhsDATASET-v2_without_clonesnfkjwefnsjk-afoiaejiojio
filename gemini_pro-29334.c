//GEMINI-pro DATASET v1.0 Category: Error handling ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ERROR_MESSAGES 10

typedef struct {
    int code;
    char *message;
} Error;

Error errors[MAX_ERROR_MESSAGES];
int num_errors = 0;

void init_errors() {
    errors[0].code = 1;
    errors[0].message = "Invalid input";
    errors[1].code = 2;
    errors[1].message = "File not found";
    errors[2].code = 3;
    errors[2].message = "Memory allocation error";
    errors[3].code = 4;
    errors[3].message = "Network error";
    errors[4].code = 5;
    errors[4].message = "Database error";
    errors[5].code = 6;
    errors[5].message = "Unknown error";
}

Error *get_error(int code) {
    for (int i = 0; i < num_errors; i++) {
        if (errors[i].code == code) {
            return &errors[i];
        }
    }
    return NULL;
}

void print_error(Error *error) {
    printf("Error: %s\n", error->message);
}

int main() {
    init_errors();

    // Simulate an error
    Error *error = get_error(3);
    if (error != NULL) {
        print_error(error);
    }

    return 0;
}