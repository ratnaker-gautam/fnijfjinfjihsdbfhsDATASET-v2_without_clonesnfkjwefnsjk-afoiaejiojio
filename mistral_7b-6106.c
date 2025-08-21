//MISTRAL-7B DATASET v1.0 Category: String manipulation ; Style: detailed
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LENGTH 100

void reverse_string(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }
}

void remove_vowels(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len; i++) {
        if (isvowel(str[i])) {
            for (int j = i; j < len; j++) {
                str[j - 1] = str[j];
            }
            len--;
            i--;
        }
    }
}

void isvowel(char ch) {
    char vowels[] = {'a', 'e', 'i', 'o', 'u'};
    for (int i = 0; i < 5; i++) {
        if (ch == vowels[i]) {
            return 1;
        }
    }
    return 0;
}

void main() {
    char input[MAX_LENGTH];
    printf("Enter a string: ");
    fgets(input, MAX_LENGTH, stdin);

    // Remove newline character from fgets
    int len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }

    printf("Original String: %s\n", input);

    reverse_string(input);
    printf("Reversed String: %s\n", input);

    remove_vowels(input);
    printf("String without vowels: %s\n", input);

    int num_spaces = 0;
    for (int i = 0; i < strlen(input); i++) {
        if (input[i] == ' ') {
            num_spaces++;
        }
    }

    // Allocate memory for new string
    char *new_string = (char *)malloc((strlen(input) - num_spaces) * sizeof(char) + 1);

    int index = 0;
    for (int i = 0; i < strlen(input); i++) {
        if (input[i] != ' ') {
            new_string[index] = input[i];
            index++;
        }
    }
    new_string[index] = '\0';

    printf("String without spaces: %s\n", new_string);

    free(new_string);
}