//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

int main() {
    char input[MAX_LENGTH];
    char output[MAX_LENGTH];
    char *token;
    int length, i;

    printf("Enter a string: ");
    fgets(input, MAX_LENGTH, stdin);
    length = strlen(input);

    printf("Original string: %s\n", input);

    // Remove leading and trailing spaces
    for (i = 0; i < length; i++) {
        if (isspace(input[i])) {
            input[i] = '\0';
            length--;
        }
    }

    printf("String without spaces: %s\n", input);

    // Reverse the string
    for (i = 0; i < length / 2; i++) {
        char temp = input[i];
        input[i] = input[length - i - 1];
        input[length - i - 1] = temp;
    }

    printf("Reversed string: %s\n", input);

    // Convert to uppercase
    for (i = 0; i < length; i++) {
        input[i] = toupper(input[i]);
    }

    printf("Uppercase string: %s\n", input);

    // Convert to lowercase
    for (i = 0; i < length; i++) {
        input[i] = tolower(input[i]);
    }

    printf("Lowercase string: %s\n", input);

    // Count the number of words
    token = strtok(input, " ");
    while (token!= NULL) {
        length++;
        token = strtok(NULL, " ");
    }

    printf("Number of words: %d\n", length);

    // Concatenate two strings
    strcpy(output, input);
    strcat(output, " world!");

    printf("Concatenated string: %s\n", output);

    return 0;
}