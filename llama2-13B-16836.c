//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: safe
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function to reverse a string
void reverse_string(char *str) {
    int i, j;
    char temp;

    // Check for null string
    if (str == NULL) {
        return;
    }

    // Reverse the string
    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

// Function to capitalize the first letter of a string
void capitalize_first_letter(char *str) {
    if (str == NULL) {
        return;
    }

    // Check if the first letter is already capitalized
    if (isupper(str[0])) {
        return;
    }

    // Capitalize the first letter
    str[0] = toupper(str[0]);
}

int main() {
    char str[] = "hello world";

    // Reverse the string
    reverse_string(str);

    // Capitalize the first letter
    capitalize_first_letter(str);

    // Print the modified string
    printf("%s\n", str);

    return 0;
}