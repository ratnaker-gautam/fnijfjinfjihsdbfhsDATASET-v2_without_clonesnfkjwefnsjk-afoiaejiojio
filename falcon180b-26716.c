//Falcon-180B DATASET v1.0 Category: Error handling ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ERRORS 10

typedef struct error_t {
    char *message;
    int line_number;
} error_t;

error_t errors[MAX_ERRORS];
int error_count = 0;

void surreal_error(int line_number, char *message) {
    if (error_count >= MAX_ERRORS) {
        printf("Cannot handle more than %d errors.\n", MAX_ERRORS);
        exit(1);
    }

    errors[error_count].message = message;
    errors[error_count].line_number = line_number;
    error_count++;
}

void surreal_print_errors() {
    if (error_count == 0) {
        printf("No errors found.\n");
        return;
    }

    printf("Errors found:\n");
    for (int i = 0; i < error_count; i++) {
        printf("Line %d: %s\n", errors[i].line_number, errors[i].message);
    }
}

int surreal_abs(int x) {
    if (x < 0) {
        surreal_error(__LINE__, "Cannot calculate absolute value of negative number.");
        return 0;
    }

    return x;
}

int surreal_sqrt(int x) {
    if (x < 0) {
        surreal_error(__LINE__, "Cannot calculate square root of negative number.");
        return 0;
    }

    return x;
}

int surreal_rand(int min, int max) {
    srand(time(NULL));
    return rand() % (max - min + 1) + min;
}

int main() {
    int x = surreal_rand(1, 10);
    int y = surreal_rand(1, 10);

    printf("Random numbers: %d and %d\n", x, y);

    int result = surreal_abs(x - y);
    printf("Absolute difference: %d\n", result);

    result = surreal_sqrt(x * y);
    printf("Square root of product: %d\n", result);

    surreal_print_errors();

    return 0;
}