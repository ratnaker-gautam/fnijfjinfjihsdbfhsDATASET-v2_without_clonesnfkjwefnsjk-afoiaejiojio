//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: standalone
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_STRING_LENGTH 1000

int main() {
    char string1[MAX_STRING_LENGTH];
    char string2[MAX_STRING_LENGTH];
    char concatenated_string[MAX_STRING_LENGTH * 2];
    char reversed_string[MAX_STRING_LENGTH];
    char *token;
    int length1, length2, i, j;

    // Get input strings from user
    printf("Enter first string: ");
    fgets(string1, MAX_STRING_LENGTH, stdin);
    length1 = strlen(string1);

    printf("Enter second string: ");
    fgets(string2, MAX_STRING_LENGTH, stdin);
    length2 = strlen(string2);

    // Concatenate two strings
    strcpy(concatenated_string, string1);
    strcat(concatenated_string, string2);

    // Reverse the concatenated string
    for (i = length1 + length2 - 1, j = 0; i >= 0; i--, j++) {
        reversed_string[j] = concatenated_string[i];
    }
    reversed_string[j] = '\0';

    // Split the concatenated string into tokens
    token = strtok(concatenated_string, " ");
    while (token!= NULL) {
        printf("%s ", token);
        token = strtok(NULL, " ");
    }

    // Convert the reversed string to uppercase
    for (i = 0; reversed_string[i]!= '\0'; i++) {
        reversed_string[i] = toupper(reversed_string[i]);
    }

    // Print the reversed string
    printf("\nReversed string: %s\n", reversed_string);

    return 0;
}