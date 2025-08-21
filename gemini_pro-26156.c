//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: unmistakable
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STR_LEN 1024

// Reverses a string in place.
void reverse_string(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }
}

// Converts a string to lowercase in place.
void to_lowercase(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len; i++) {
        str[i] = tolower(str[i]);
    }
}

// Converts a string to uppercase in place.
void to_uppercase(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len; i++) {
        str[i] = toupper(str[i]);
    }
}

// Replaces all occurrences of a character in a string with another character.
void replace_char(char *str, char old_char, char new_char) {
    int len = strlen(str);
    for (int i = 0; i < len; i++) {
        if (str[i] == old_char) {
            str[i] = new_char;
        }
    }
}

// Removes all occurrences of a character from a string.
void remove_char(char *str, char c) {
    int len = strlen(str);
    int new_len = len;
    for (int i = 0; i < len; i++) {
        if (str[i] == c) {
            new_len--;
        }
    }
    char *new_str = malloc(new_len + 1);
    int j = 0;
    for (int i = 0; i < len; i++) {
        if (str[i] != c) {
            new_str[j++] = str[i];
        }
    }
    new_str[j] = '\0';
    strcpy(str, new_str);
    free(new_str);
}

// Trims whitespace from the beginning and end of a string.
void trim_whitespace(char *str) {
    int len = strlen(str);
    int start = 0;
    while (str[start] == ' ') {
        start++;
    }
    int end = len - 1;
    while (str[end] == ' ') {
        end--;
    }
    char *new_str = malloc(end - start + 2);
    strncpy(new_str, str + start, end - start + 1);
    new_str[end - start + 1] = '\0';
    strcpy(str, new_str);
    free(new_str);
}

// Splits a string into an array of strings, using a delimiter.
char **split_string(char *str, char delimiter) {
    int num_tokens = 1;
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == delimiter) {
            num_tokens++;
        }
    }
    char **tokens = malloc(sizeof(char *) * num_tokens);
    char *token = strtok(str, &delimiter);
    int i = 0;
    while (token != NULL) {
        tokens[i++] = token;
        token = strtok(NULL, &delimiter);
    }
    return tokens;
}

// Joins an array of strings into a single string, using a delimiter.
char *join_strings(char **strings, int num_strings, char delimiter) {
    int total_len = 0;
    for (int i = 0; i < num_strings; i++) {
        total_len += strlen(strings[i]);
    }
    total_len += num_strings - 1;  // for the delimiters
    char *joined_str = malloc(total_len + 1);
    int j = 0;
    for (int i = 0; i < num_strings; i++) {
        strcpy(joined_str + j, strings[i]);
        j += strlen(strings[i]);
        if (i < num_strings - 1) {
            joined_str[j++] = delimiter;
        }
    }
    joined_str[j] = '\0';
    return joined_str;
}

// Tests the string manipulation functions.
int main() {
    char str[] = "Hello, world!";

    printf("Original string: %s\n", str);
    reverse_string(str);
    printf("Reversed string: %s\n", str);
    to_lowercase(str);
    printf("Lowercase string: %s\n", str);
    to_uppercase(str);
    printf("Uppercase string: %s\n", str);
    replace_char(str, 'l', 'L');
    printf("Replaced 'l' with 'L': %s\n", str);
    remove_char(str, '!');
    printf("Removed '!': %s\n", str);
    trim_whitespace(str);
    printf("Trimmed whitespace: %s\n", str);

    char **tokens = split_string(str, ' ');
    printf("Split string: ");
    for (int i = 0; tokens[i] != NULL; i++) {
        printf("%s ", tokens[i]);
    }
    printf("\n");
    char *joined_str = join_strings(tokens, 2, ' ');
    printf("Joined strings: %s\n", joined_str);

    free(tokens);
    free(joined_str);
    return 0;
}