//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Custom string manipulation functions
char* my_strchr(const char* str, int c) {
    while (*str != '\0') {
        if (*str == c) {
            return (char*)str;
        }
        str++;
    }
    return NULL;
}

char* my_strrchr(const char* str, int c) {
    const char* found = NULL;
    while (*str != '\0') {
        if (*str == c) {
            found = str;
        }
        str++;
    }
    return (char*)found;
}

char* my_strstr(const char* str, const char* substring) {
    size_t len = strlen(substring);
    while (*str != '\0') {
        if (strncmp(str, substring, len) == 0) {
            return (char*)str;
        }
        str++;
    }
    return NULL;
}

char* my_strtok(char* str, const char* delim) {
    static char* saved_ptr = NULL;
    if (str == NULL) {
        str = saved_ptr;
    }
    if (str == NULL || *str == '\0') {
        return NULL;
    }
    char* start = str;
    while (*str != '\0') {
        if (my_strchr(delim, *str) != NULL) {
            *str = '\0';
            saved_ptr = str + 1;
            return start;
        }
        str++;
    }
    saved_ptr = NULL;
    return start;
}

// Example usage
int main() {
    char str[] = "This is a test string with spaces";

    // Find the first occurrence of a character
    char* found = my_strchr(str, 'i');
    if (found != NULL) {
        printf("Character 'i' found at position %ld\n", found - str);
    }

    // Find the last occurrence of a character
    found = my_strrchr(str, 's');
    if (found != NULL) {
        printf("Last occurrence of 's' found at position %ld\n", found - str);
    }

    // Find a substring within a string
    char* substring = my_strstr(str, "with");
    if (substring != NULL) {
        printf("Substring 'with' found at position %ld\n", substring - str);
    }

    // Tokenize a string using a delimiter
    char* token = my_strtok(str, " ");
    while (token != NULL) {
        printf("Token: '%s'\n", token);
        token = my_strtok(NULL, " ");
    }

    return 0;
}