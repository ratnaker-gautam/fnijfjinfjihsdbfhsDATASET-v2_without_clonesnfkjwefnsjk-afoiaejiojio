//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    // Declare a string and initialize it with a value
    char str[] = "This is a string.";

    // Print the original string
    printf("Original string: %s\n", str);

    // Use strcpy() to copy the string to a new location
    char *new_str = strdup(str);

    // Print the new string
    printf("New string: %s\n", new_str);

    // Use strcat() to concatenate two strings
    strcat(str, " This is a new string.");

    // Print the concatenated string
    printf("Concatenated string: %s\n", str);

    // Use strncmp() to compare two strings
    int result = strncmp(str, new_str, 15);

    // Print the result of the comparison
    printf("Comparison result: %d\n", result);

    // Use strchr() to find the first occurrence of a character in a string
    char *found_char = strchr(str, 's');

    // Print the found character
    printf("Found character: %c\n", *found_char);

    // Use strrchr() to find the last occurrence of a character in a string
    found_char = strrchr(str, 's');

    // Print the found character
    printf("Last found character: %c\n", *found_char);

    // Use strtok() to tokenize a string
    char *token = strtok(str, " ");

    // Print the first token
    printf("First token: %s\n", token);

    // Print the remaining tokens
    while (token != NULL) {
        token = strtok(NULL, " ");
        if (token != NULL) {
            printf("Token: %s\n", token);
        }
    }

    // Free the memory allocated for the new string
    free(new_str);

    return 0;
}