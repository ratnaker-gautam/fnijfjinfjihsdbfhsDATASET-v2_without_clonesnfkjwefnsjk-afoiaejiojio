//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 1000

int main() {
    char input_string[MAX_SIZE];
    char new_string[MAX_SIZE];
    int length, i;

    // Get input string from user
    printf("Enter a string: ");
    fgets(input_string, MAX_SIZE, stdin);
    length = strlen(input_string);

    // Remove all white spaces from input string
    for (i = 0; i < length; i++) {
        if (isspace(input_string[i])) {
            input_string[i] = '\0';
            length--;
        }
    }

    // Reverse the input string
    for (i = 0; i < length / 2; i++) {
        char temp = input_string[i];
        input_string[i] = input_string[length - i - 1];
        input_string[length - i - 1] = temp;
    }

    // Convert all characters to uppercase
    for (i = 0; i < length; i++) {
        input_string[i] = toupper(input_string[i]);
    }

    // Copy input string to new string
    strcpy(new_string, input_string);

    // Reverse the new string
    for (i = 0; i < length / 2; i++) {
        char temp = new_string[i];
        new_string[i] = new_string[length - i - 1];
        new_string[length - i - 1] = temp;
    }

    // Convert all characters to lowercase
    for (i = 0; i < length; i++) {
        new_string[i] = tolower(new_string[i]);
    }

    // Print the modified string
    printf("Modified string: %s\n", new_string);

    return 0;
}