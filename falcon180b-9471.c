//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: creative
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000 // Maximum length of a string

void reverse_string(char *str) {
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

void remove_whitespace(char *str) {
    int i = 0, j = 0;

    while (str[i]!= '\0') {
        if (!isspace(str[i])) {
            str[j] = str[i];
            j++;
        }
        i++;
    }
    str[j] = '\0';
}

int main() {
    char input_string[MAX_LENGTH];
    char reversed_string[MAX_LENGTH];
    char string_without_whitespace[MAX_LENGTH];

    printf("Enter a string: ");
    fgets(input_string, MAX_LENGTH, stdin);

    // Remove trailing newline character
    input_string[strcspn(input_string, "\n")] = '\0';

    printf("Original string: %s\n", input_string);

    reverse_string(input_string);
    printf("Reversed string: %s\n", input_string);

    remove_whitespace(input_string);
    printf("String without whitespace: %s\n", input_string);

    return 0;
}