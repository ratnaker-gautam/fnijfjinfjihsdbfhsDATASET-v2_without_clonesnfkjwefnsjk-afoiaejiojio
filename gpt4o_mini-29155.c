//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: satisfied
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LENGTH 100

void toCatLanguage(const char *input, char *output) {
    int j = 0;
    for (int i = 0; input[i] != '\0'; i++) {
        // Capitalize vowels and add "meow" to each word
        if (strchr("aeiouAEIOU", input[i])) {
            output[j++] = toupper(input[i]);
        } else {
            output[j++] = input[i];
        }
        
        // If the character is a space or punctuation, we need to add "meow"
        if (isspace(input[i]) || ispunct(input[i])) {
            output[j++] = ' ';
            output[j++] = 'm';
            output[j++] = 'e';
            output[j++] = 'o';
            output[j++] = 'w';
            output[j++] = ' ';
        }
    }
    // Adding "meow" at the end of the output string
    output[j++] = 'm';
    output[j++] = 'e';
    output[j++] = 'o';
    output[j++] = 'w';
    output[j++] = '\0'; // Null-terminate the string
}

int main() {
    char input[MAX_LENGTH];
    char output[MAX_LENGTH * 2]; // To store the cat language phrase

    printf("Welcome to the English to Cat Language Translator!\n");
    printf("Enter a phrase in English: ");
    fgets(input, sizeof(input), stdin);

    // Remove the newline character at the end if present
    input[strcspn(input, "\n")] = 0;

    toCatLanguage(input, output);

    printf("Cat Language Translation: %s\n", output);

    return 0;
}