//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: retro
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_STR_LEN 50
#define SPACE_CHAR ' '
#define NEW_LINE_CHAR '\n'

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

// Function to print a string in reverse
void print_reverse(char *str) {
    int i;

    for (i = 0; str[i] != '\0'; i++) {
        printf("%c", str[i]);
    }
}

// Function to print a string with spaces and new lines
void print_with_spaces(char *str) {
    int i;

    for (i = 0; str[i] != '\0'; i++) {
        if (str[i] == SPACE_CHAR) {
            printf(" %c", str[i]);
        } else {
            printf("%c", str[i]);
        }
        if (str[i] == NEW_LINE_CHAR) {
            printf("\n");
        }
    }
}

int main() {
    char str[MAX_STR_LEN];

    // Get a string from the user
    printf("Enter a string: ");
    fgets(str, MAX_STR_LEN, stdin);

    // Reverse the string
    reverse_string(str);

    // Print the reversed string
    print_reverse(str);

    // Print the string with spaces and new lines
    print_with_spaces(str);

    return 0;
}