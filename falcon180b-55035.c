//Falcon-180B DATASET v1.0 Category: Error handling ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

#define MAX_ERROR_MESSAGES 10
#define MAX_ERROR_MESSAGE_LENGTH 100

typedef struct {
    char *message;
} error_message_t;

static error_message_t error_messages[MAX_ERROR_MESSAGES];
static int error_message_count = 0;

void add_error_message(const char *format,...) {
    va_list args;
    va_start(args, format);
    char message[MAX_ERROR_MESSAGE_LENGTH];
    vsnprintf(message, MAX_ERROR_MESSAGE_LENGTH, format, args);
    va_end(args);

    if (error_message_count >= MAX_ERROR_MESSAGES) {
        fprintf(stderr, "Error: Maximum number of error messages reached.\n");
        return;
    }

    error_messages[error_message_count].message = strdup(message);
    error_message_count++;
}

void print_error_messages() {
    if (error_message_count == 0) {
        printf("No errors.\n");
        return;
    }

    for (int i = 0; i < error_message_count; i++) {
        printf("%s\n", error_messages[i].message);
    }
}

int main() {
    // Example usage
    int result = divide(10, 0);

    if (result == -1) {
        print_error_messages();
        return 1;
    }

    printf("Result: %d\n", result);
    return 0;
}

int divide(int dividend, int divisor) {
    if (divisor == 0) {
        add_error_message("Division by zero is not allowed.");
        return -1;
    }

    int result = dividend / divisor;

    if (result == 0) {
        add_error_message("Result of division is zero.");
        return -1;
    }

    return result;
}