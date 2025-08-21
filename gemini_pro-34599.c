//GEMINI-pro DATASET v1.0 Category: User Input Sanitizer ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LEN 1024

// Function to sanitize integer input
int sanitize_int(char* input) {
    int num;
    if (strlen(input) == 0) {
        printf("Invalid input. Please enter an integer: ");
        return sanitize_int(input);
    }
    for (int i = 0; i < strlen(input); i++) {
        if (!isdigit(input[i])) {
            printf("Invalid input. Please enter an integer: ");
            return sanitize_int(input);
        }
    }
    num = atoi(input);
    return num;
}

// Function to sanitize floating-point input
float sanitize_float(char* input) {
    float num;
    if (strlen(input) == 0) {
        printf("Invalid input. Please enter a floating-point number: ");
        return sanitize_float(input);
    }
    for (int i = 0; i < strlen(input); i++) {
        if (!isdigit(input[i]) && input[i] != '.' && input[i] != '-') {
            printf("Invalid input. Please enter a floating-point number: ");
            return sanitize_float(input);
        }
    }
    num = atof(input);
    return num;
}

// Function to sanitize string input
char* sanitize_string(char* input) {
    int len = strlen(input);
    char* sanitized = malloc(len + 1);
    for (int i = 0; i < len; i++) {
        if (!isalnum(input[i]) && input[i] != ' ') {
            sanitized[i] = '_';
        } else {
            sanitized[i] = input[i];
        }
    }
    sanitized[len] = '\0';
    return sanitized;
}

int main() {
    // Get integer input
    printf("Enter an integer: ");
    char int_input[MAX_INPUT_LEN];
    fgets(int_input, MAX_INPUT_LEN, stdin);
    int num = sanitize_int(int_input);
    printf("Sanitized integer: %d\n", num);

    // Get floating-point input
    printf("Enter a floating-point number: ");
    char float_input[MAX_INPUT_LEN];
    fgets(float_input, MAX_INPUT_LEN, stdin);
    float fnum = sanitize_float(float_input);
    printf("Sanitized floating-point number: %.2f\n", fnum);

    // Get string input
    printf("Enter a string: ");
    char string_input[MAX_INPUT_LEN];
    fgets(string_input, MAX_INPUT_LEN, stdin);
    char* sanitized_string = sanitize_string(string_input);
    printf("Sanitized string: %s\n", sanitized_string);

    return 0;
}