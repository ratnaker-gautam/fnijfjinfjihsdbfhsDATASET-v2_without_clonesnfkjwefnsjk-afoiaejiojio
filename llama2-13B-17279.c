//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: retro
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_STR_LEN 20

// Function to reverse a string
void reverse_str(char *str) {
    int i, j;
    char temp;

    for (i = 0; i < strlen(str); i++) {
        j = strlen(str) - i - 1;
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

// Function to capitalize the first letter of a string
void capitalize_first(char *str) {
    if (str[0] == 'a' || str[0] == 'A') {
        str[0] = str[0] - 'a' + 'A';
    }
}

// Function to remove leading and trailing spaces from a string
void trim(char *str) {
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
    char str[MAX_STR_LEN];

    // Ask the user for a string
    printf("Enter a string: ");
    fgets(str, MAX_STR_LEN, stdin);

    // Reverse the string
    reverse_str(str);

    // Capitalize the first letter
    capitalize_first(str);

    // Remove leading and trailing spaces
    trim(str);

    // Print the modified string
    printf("The modified string is: %s\n", str);

    return 0;
}