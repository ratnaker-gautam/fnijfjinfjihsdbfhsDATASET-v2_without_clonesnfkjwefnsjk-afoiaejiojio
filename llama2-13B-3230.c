//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: active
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

// Function to remove leading and trailing spaces from a string
void trim_string(char *str) {
    int i, j;

    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        if (isspace(str[i])) {
            str[i] = '\0';
        } else {
            break;
        }
    }
}

// Function to capitalize the first letter of a string
void capitalize_string(char *str) {
    if (str[0] == ' ') {
        str[0] = toupper(str[0]);
    } else {
        str[0] = tolower(str[0]);
    }
}

int main() {
    char str1[] = "hello world";
    char str2[] = "   this is a test   ";
    char str3[] = "hello";

    // Reverse the first string
    reverse_string(str1);
    printf("Reversed string: %s\n", str1);

    // Remove leading and trailing spaces from the second string
    trim_string(str2);
    printf("Trimmed string: %s\n", str2);

    // Capitalize the first letter of the third string
    capitalize_string(str3);
    printf("Capitalized string: %s\n", str3);

    return 0;
}