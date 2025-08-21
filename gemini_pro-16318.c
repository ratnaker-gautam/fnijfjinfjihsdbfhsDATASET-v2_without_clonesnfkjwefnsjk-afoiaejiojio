//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: detailed
#include <stdio.h>
#include <string.h>

// Define a custom string manipulation function
char *my_strtok(char *str, const char *delim) {
    static char *ptr = NULL;

    // Check if the string is empty
    if (str == NULL) {
        ptr = NULL;
        return NULL;
    }

    // Initialize the pointer if it's the first call
    if (ptr == NULL) {
        ptr = str;
    }

    // Find the first occurrence of the delimiter
    char *p = strchr(ptr, *delim);

    // If the delimiter is not found, return NULL
    if (p == NULL) {
        ptr = NULL;
        return NULL;
    }

    // Replace the delimiter with a null character to split the string
    *p = '\0';

    // Advance the pointer to the next character after the delimiter
    ptr = p + 1;

    // Return the token
    return str;
}

int main() {
    // Define a string and a delimiter
    char str[] = "Hello, world!";
    const char *delim = ",";

    // Use the custom string manipulation function to tokenize the string
    char *token;
    while ((token = my_strtok(str, delim)) != NULL) {
        // Print the token
        printf("%s\n", token);
    }

    return 0;
}