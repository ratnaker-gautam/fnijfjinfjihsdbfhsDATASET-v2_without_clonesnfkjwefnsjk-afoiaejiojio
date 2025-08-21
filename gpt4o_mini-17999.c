//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 1000
#define MAX_WORDS 100

void toCatLanguage(char *input, char *output) {
    char *token;
    char *words[MAX_WORDS];
    int count = 0;

    // Tokenize the input string based on spaces
    token = strtok(input, " ");
    while (token != NULL && count < MAX_WORDS) {
        words[count] = token;
        count++;
        token = strtok(NULL, " ");
    }

    // Build the Cat Language representation
    output[0] = '\0';  // Clear output string
    for (int i = count - 1; i >= 0; i--) { // Reverse the order of words
        strcat(output, words[i]);
        strcat(output, " meow"); // Add meow to each word
        if (i > 0) {
            strcat(output, " "); // Add space between words
        }
    }
}

int main() {
    char input[MAX_LEN];
    char output[MAX_LEN];

    printf("Welcome to the Cat Language Translator!\n");
    printf("Please enter a phrase to translate (max 999 characters):\n");

    // Read input
    if (fgets(input, MAX_LEN, stdin) != NULL) {
        // Remove the newline character from input
        input[strcspn(input, "\n")] = 0;
        // Translate to Cat Language
        toCatLanguage(input, output);
        // Display the translated sentence
        printf("In Cat Language, it is:\n%s\n", output);
    } else {
        printf("Error reading input.\n");
    }

    return 0;
}