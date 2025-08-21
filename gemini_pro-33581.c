//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    // Initialize a string
    char str[] = "Hello, world!";

    // Print the original string
    printf("Original string: %s\n", str);

    // Reverse the string
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }

    // Print the reversed string
    printf("Reversed string: %s\n", str);

    // Convert the string to uppercase
    for (int i = 0; i < len; i++) {
        if (str[i] >= 'a' && str[i] <= 'z') {
            str[i] -= 32;
        }
    }

    // Print the uppercase string
    printf("Uppercase string: %s\n", str);

    // Convert the string to lowercase
    for (int i = 0; i < len; i++) {
        if (str[i] >= 'A' && str[i] <= 'Z') {
            str[i] += 32;
        }
    }

    // Print the lowercase string
    printf("Lowercase string: %s\n", str);

    // Remove all spaces from the string
    int newLen = 0;
    for (int i = 0; i < len; i++) {
        if (str[i] != ' ') {
            str[newLen++] = str[i];
        }
    }
    str[newLen] = '\0';

    // Print the string with no spaces
    printf("String with no spaces: %s\n", str);

    // Return 0 to indicate success
    return 0;
}