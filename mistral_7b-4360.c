//MISTRAL-7B DATASET v1.0 Category: URL Sanitizer ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>
#include <stddef.h>

#define MAX_LEN 256

typedef struct {
    char str[MAX_LEN];
    size_t len;
} string_t;

// Function to check if a character is valid in a URL
bool is_valid_char(char c) {
    return (isalnum(c) || (c == '.' || c == '_' || c == '-'));
}

// Function to sanitize a string by removing invalid characters and spaces
void sanitize_string(string_t *str) {
    size_t i = 0, j = 0;

    while (str->str[i] != '\0') {
        if (is_valid_char(str->str[i])) {
            str->str[j++] = str->str[i];
        }
        i++;
    }

    str->len = j;
    str->str[j] = '\0';
}

int main() {
    string_t user_input;

    printf("Enter a URL: ");
    fgets(user_input.str, MAX_LEN, stdin);

    // Remove newline character from user input
    user_input.len = strlen(user_input.str);
    if (user_input.len > 0 && user_input.str[user_input.len - 1] == '\n') {
        user_input.str[user_input.len - 1] = '\0';
    }

    printf("You entered: %s\n", user_input.str);

    sanitize_string(&user_input);
    printf("Sanitized URL: %s\n", user_input.str);

    return 0;
}