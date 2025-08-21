//Falcon-180B DATASET v1.0 Category: User Input Sanitizer ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <limits.h>

#define MAX_INPUT_LENGTH 100

int is_numeric(const char* input) {
    for (int i = 0; input[i]!= '\0'; i++) {
        if (!isdigit(input[i])) {
            return 0;
        }
    }
    return 1;
}

int is_negative(const char* input) {
    if (input[0] == '-') {
        return 1;
    }
    return 0;
}

int is_positive(const char* input) {
    if (input[0] == '+') {
        return 1;
    }
    return 0;
}

int is_decimal(const char* input) {
    if (strchr(input, '.')!= NULL) {
        return 1;
    }
    return 0;
}

int is_integer(const char* input) {
    if (is_numeric(input) &&!is_decimal(input)) {
        return 1;
    }
    return 0;
}

int is_float(const char* input) {
    if (is_numeric(input) && is_decimal(input)) {
        return 1;
    }
    return 0;
}

int is_valid_input(const char* input) {
    if (is_negative(input) || is_positive(input)) {
        return 1;
    }
    if (is_integer(input)) {
        return 1;
    }
    if (is_float(input)) {
        return 1;
    }
    return 0;
}

int main() {
    char input[MAX_INPUT_LENGTH];
    printf("Enter a number: ");
    fgets(input, MAX_INPUT_LENGTH, stdin);
    if (is_valid_input(input)) {
        printf("Valid input.\n");
    } else {
        printf("Invalid input.\n");
    }
    return 0;
}