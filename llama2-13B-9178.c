//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: medieval
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_STR_LEN 100

void reverse_string(char *str);
void print_string(char *str);

int main() {
    char str[MAX_STR_LEN];
    char *p;

    // Ask the user for input
    printf("Enter a string: ");
    fgets(str, MAX_STR_LEN, stdin);

    // Reverse the string
    reverse_string(str);

    // Print the reversed string
    print_string(str);

    return 0;
}

void reverse_string(char *str) {
    int i, j;
    char temp;

    // Initialize the temporary variable
    temp = '\0';

    // Loop through the string from the end to the beginning
    for (i = strlen(str) - 1; i >= 0; i--) {
        // Store the current character in the temporary variable
        temp = str[i];

        // Add the current character to the beginning of the string
        str[i] = temp;
    }
}

void print_string(char *str) {
    int i;

    // Loop through the string and print each character
    for (i = 0; i < strlen(str); i++) {
        printf("%c", str[i]);
    }
}