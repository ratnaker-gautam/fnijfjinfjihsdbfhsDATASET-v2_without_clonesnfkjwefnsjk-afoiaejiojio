//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

void reverse(char* str) {
    int i = 0;
    int j = strlen(str) - 1;

    while (i < j) {
        char temp = str[i];
        str[i] = str[j];
        str[j] = temp;

        i++;
        j--;
    }
}

void capitalize(char* str) {
    int i = 0;

    while (str[i]!= '\0') {
        if (isalpha(str[i])) {
            str[i] = toupper(str[i]);
        }

        i++;
    }
}

void remove_whitespace(char* str) {
    int i = 0;
    int j = 0;

    while (str[i]!= '\0') {
        if (!isspace(str[i])) {
            str[j++] = str[i];
        }

        i++;
    }

    str[j] = '\0';
}

int main() {
    char input[MAX_LENGTH];

    printf("Enter a string: ");
    fgets(input, MAX_LENGTH, stdin);

    printf("Original string: %s\n", input);

    reverse(input);
    printf("Reversed string: %s\n", input);

    capitalize(input);
    printf("Capitalized string: %s\n", input);

    remove_whitespace(input);
    printf("String without whitespace: %s\n", input);

    return 0;
}