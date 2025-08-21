//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: imaginative
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 1000

int main() {

    char input[MAX_SIZE];
    char output[MAX_SIZE];
    char reversed[MAX_SIZE];
    char *token;
    int i, j, k;

    printf("Enter a string: ");
    fgets(input, MAX_SIZE, stdin);

    // Remove leading and trailing whitespace
    for (i = 0; i < strlen(input); i++) {
        if (isspace(input[i])) {
            input[i] = '\0';
            break;
        }
    }
    for (j = strlen(input) - 1; j >= 0; j--) {
        if (isspace(input[j])) {
            input[j] = '\0';
            break;
        }
    }

    // Reverse the string
    for (i = strlen(input) - 1, j = 0; i >= 0; i--, j++) {
        reversed[j] = input[i];
    }
    reversed[j] = '\0';

    // Convert all characters to uppercase
    for (i = 0; reversed[i]!= '\0'; i++) {
        reversed[i] = toupper(reversed[i]);
    }

    // Convert the string to lowercase
    for (i = 0; input[i]!= '\0'; i++) {
        input[i] = tolower(input[i]);
    }

    // Count the number of words in the string
    token = strtok(input, " ");
    k = 0;
    while (token!= NULL) {
        k++;
        token = strtok(NULL, " ");
    }

    // Print the reversed string and the number of words
    printf("Reversed string: %s\n", reversed);
    printf("Number of words: %d\n", k);

    return 0;
}