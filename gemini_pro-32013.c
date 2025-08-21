//GEMINI-pro DATASET v1.0 Category: User Input Sanitizer ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

// Function to check if a string is a number
int is_number(const char *str)
{
    int i;

    for (i = 0; str[i] != '\0'; i++) {
        if (!isdigit(str[i])) {
            return 0;
        }
    }

    return 1;
}

// Get a sanitized string from the user
int get_sanitized_string(char *str, int max_len)
{
    int i;

    // Get the string from the user
    if (fgets(str, max_len, stdin) == NULL) {
        return -1;
    }

    // Remove the newline character
    for (i = 0; str[i] != '\0'; i++) {
        if (str[i] == '\n') {
            str[i] = '\0';
            break;
        }
    }

    // Check if the string is a number
    if (is_number(str)) {
        return -3;
    }

    // Check if the string contains any special characters
    for (i = 0; str[i] != '\0'; i++) {
        if (!isalpha(str[i])) {
            return -2;
        }
    }

    return 0;
}

// Get a sanitized integer from the user
int get_sanitized_integer(int *num)
{
    char str[100];

    // Get a sanitized string from the user
    if (get_sanitized_string(str, 100) != 0) {
        return -1;
    }

    // Convert the string to an integer
    *num = atoi(str);

    return 0;
}

// Main function
int main()
{
    char name[100];
    int age;

    // Get a sanitized string from the user
    if (get_sanitized_string(name, 100) != 0) {
        return -1;
    }

    // Get a sanitized integer from the user
    if (get_sanitized_integer(&age) != 0) {
        return -2;
    }

    // Print the sanitized data
    printf("Name: %s\n", name);
    printf("Age: %d\n", age);

    return 0;
}