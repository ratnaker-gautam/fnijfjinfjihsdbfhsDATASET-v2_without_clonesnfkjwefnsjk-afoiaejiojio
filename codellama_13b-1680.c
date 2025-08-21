//Code Llama-13B DATASET v1.0 Category: String manipulation ; Style: light-weight
#include <stdio.h>
#include <string.h>

int main() {
    char str1[100] = "Hello, World!";
    char str2[100] = "Goodbye, World!";

    // Concatenate two strings
    strcat(str1, str2);
    printf("%s\n", str1);

    // Replace a substring
    char* substr = "Goodbye";
    char* repl = "Goodnight";
    char* result = strstr(str1, substr);
    if (result != NULL) {
        strcpy(result, repl);
    }
    printf("%s\n", str1);

    // Split a string into two parts
    char* delim = "World";
    char* part1 = strtok(str1, delim);
    char* part2 = strtok(NULL, delim);
    printf("%s %s\n", part1, part2);

    // Check if a string contains a substring
    char* substr2 = "World";
    if (strstr(str1, substr2) != NULL) {
        printf("Substring found\n");
    } else {
        printf("Substring not found\n");
    }

    // Check if a string starts with a prefix
    char* prefix = "Hello";
    if (strncmp(str1, prefix, strlen(prefix)) == 0) {
        printf("String starts with prefix\n");
    } else {
        printf("String does not start with prefix\n");
    }

    // Check if a string ends with a suffix
    char* suffix = "!";
    if (strncmp(str1 + strlen(str1) - strlen(suffix), suffix, strlen(suffix)) == 0) {
        printf("String ends with suffix\n");
    } else {
        printf("String does not end with suffix\n");
    }

    return 0;
}