//Falcon-180B DATASET v1.0 Category: User Input Sanitizer ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 1024

int is_valid_input(char *input);
void sanitize_input(char *input);

int main() {
    char input[MAX_INPUT_SIZE];

    printf("Enter your input: ");
    fgets(input, MAX_INPUT_SIZE, stdin);

    if (is_valid_input(input)) {
        printf("Valid input: %s\n", input);
    } else {
        printf("Invalid input: %s\n", input);
    }

    return 0;
}

int is_valid_input(char *input) {
    int i;
    int has_special_chars = 0;

    for (i = 0; input[i]!= '\0'; i++) {
        if (!isalpha(input[i]) &&!isdigit(input[i])) {
            has_special_chars = 1;
            break;
        }
    }

    if (has_special_chars) {
        return 0;
    } else {
        return 1;
    }
}

void sanitize_input(char *input) {
    int i, j;
    char sanitized_input[MAX_INPUT_SIZE];

    j = 0;
    for (i = 0; input[i]!= '\0'; i++) {
        if (isalpha(input[i]) || isdigit(input[i])) {
            sanitized_input[j++] = input[i];
        }
    }
    sanitized_input[j] = '\0';

    strcpy(input, sanitized_input);
}