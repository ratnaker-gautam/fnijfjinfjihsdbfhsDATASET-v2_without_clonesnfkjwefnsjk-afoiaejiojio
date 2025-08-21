//Falcon-180B DATASET v1.0 Category: User Input Sanitizer ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LENGTH 100

int is_number(char* input) {
    for (int i = 0; i < strlen(input); i++) {
        if (!isdigit(input[i])) {
            return 0;
        }
    }
    return 1;
}

int is_alphabet(char* input) {
    for (int i = 0; i < strlen(input); i++) {
        if (!isalpha(input[i])) {
            return 0;
        }
    }
    return 1;
}

int is_valid_input(char* input) {
    if (strlen(input) > MAX_INPUT_LENGTH) {
        printf("Input too long\n");
        return 0;
    }
    if (is_number(input)) {
        printf("Input contains only numbers\n");
        return 0;
    }
    if (is_alphabet(input)) {
        printf("Input contains only alphabetical characters\n");
        return 0;
    }
    return 1;
}

int main() {
    char input[MAX_INPUT_LENGTH];
    while (1) {
        printf("Enter input: ");
        fgets(input, MAX_INPUT_LENGTH, stdin);
        if (is_valid_input(input)) {
            printf("Valid input\n");
        }
    }
    return 0;
}