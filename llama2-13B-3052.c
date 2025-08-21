//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: calm
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function to reverse a string
void reverse_string(char *str) {
    int i, j;
    char temp;

    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

// Function to capitalize the first letter of a string
void capitalize_first_letter(char *str) {
    if (strlen(str) > 0) {
        str[0] = toupper(str[0]);
    }
}

// Function to remove leading and trailing spaces from a string
void remove_spaces(char *str) {
    int i, j;

    for (i = 0, j = 0; str[i] != '\0'; i++) {
        if (str[i] != ' ' && str[i] != '\t') {
            str[j] = str[i];
            j++;
        }
    }
    str[j] = '\0';
}

int main() {
    char str[50];

    // Example 1: Reverse a string
    printf("Original string: %s\n", "hello world");
    reverse_string(str);
    printf("Reversed string: %s\n", str);

    // Example 2: Capitalize the first letter of a string
    printf("Original string: %s\n", "hello world");
    capitalize_first_letter(str);
    printf("Capitalized string: %s\n", str);

    // Example 3: Remove leading and trailing spaces from a string
    printf("Original string: %s\n", "   hello world   ");
    remove_spaces(str);
    printf("String after removing spaces: %s\n", str);

    return 0;
}