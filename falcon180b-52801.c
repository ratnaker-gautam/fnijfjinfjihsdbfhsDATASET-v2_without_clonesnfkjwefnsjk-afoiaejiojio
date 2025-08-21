//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

void reverse(char* str) {
    int i, j;
    char temp;

    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        temp = *(str + i);
        *(str + i) = *(str + j);
        *(str + j) = temp;
    }
}

int main() {
    char input_string[MAX_LENGTH];
    char reversed_string[MAX_LENGTH];
    char *token;

    printf("Enter a string: ");
    fgets(input_string, MAX_LENGTH, stdin);

    // Remove leading and trailing white spaces
    input_string[strcspn(input_string, "\n")] = '\0';
    input_string[strspn(input_string, " ")] = '\0';

    // Reverse the string
    reverse(input_string);

    // Convert to uppercase
    for (int i = 0; input_string[i]!= '\0'; i++) {
        input_string[i] = toupper(input_string[i]);
    }

    // Tokenize the string into words
    token = strtok(input_string, " ");
    while (token!= NULL) {
        strcat(reversed_string, token);
        strcat(reversed_string, " ");
        token = strtok(NULL, " ");
    }

    // Remove trailing space from reversed_string
    reversed_string[strcspn(reversed_string, "\n")] = '\0';

    printf("Reversed string with words in uppercase: %s\n", reversed_string);

    return 0;
}