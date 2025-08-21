//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

void reverse(char *str) {
    int i = 0, j = strlen(str) - 1;
    char temp;

    while (i < j) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
        i++;
        j--;
    }
}

void removeSpaces(char *str) {
    int i = 0, j = 0;

    while (str[i]) {
        if (!isspace(str[i])) {
            str[j++] = str[i];
        }
        i++;
    }
    str[j] = '\0';
}

void capitalize(char *str) {
    int i = 0;

    while (str[i]) {
        if (isalpha(str[i])) {
            str[i] = toupper(str[i]);
        }
        i++;
    }
}

int main() {
    char input[MAX_LENGTH];
    char output[MAX_LENGTH];

    printf("Enter a string: ");
    fgets(input, MAX_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0';

    printf("Original string: %s\n", input);

    reverse(input);
    printf("Reversed string: %s\n", input);

    removeSpaces(input);
    printf("String without spaces: %s\n", input);

    capitalize(input);
    printf("Capitalized string: %s\n", input);

    strcpy(output, input);
    strcat(output, " (reversed)");
    printf("Concatenated string: %s\n", output);

    return 0;
}