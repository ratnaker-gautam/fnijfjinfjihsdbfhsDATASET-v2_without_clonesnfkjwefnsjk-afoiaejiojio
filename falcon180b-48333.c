//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

// Define the alien language words and their translations
struct word {
    char alien[MAX_WORD_LENGTH];
    char english[MAX_WORD_LENGTH];
};

struct word words[MAX_WORDS] = {
    {"Zorblatt", "Hello"},
    {"Flibberjab", "Goodbye"},
    {"Gronk", "Yes"},
    {"Plooble", "No"},
    {"Fizzbin", "Thank you"},
    {"Snurp", "Please"},
    {"Quizzik", "How are you?"},
    {"Wazzle", "I'm fine, thank you."},
    {"Mip", "What is your name?"},
    {"Norp", "My name is"},
    {"Foozle", "Where is the bathroom?"},
    {"Barzle", "Excuse me"},
    {"Bazzle", "Sorry"},
    {"Dazzle", "Can you help me?"},
    {"Eazzle", "I love you"}
};

int main(int argc, char *argv[]) {
    char input[MAX_WORD_LENGTH];
    int i, j, k;

    // Get user input
    printf("Enter a sentence in alien language: ");
    fgets(input, MAX_WORD_LENGTH, stdin);

    // Remove newline character from input
    input[strcspn(input, "\n")] = '\0';

    // Convert input to lowercase
    for (i = 0; input[i]!= '\0'; i++) {
        input[i] = tolower(input[i]);
    }

    // Tokenize input
    char *token = strtok(input, " ");
    while (token!= NULL) {
        int found = 0;

        // Search for word in dictionary
        for (j = 0; j < MAX_WORDS; j++) {
            if (strcmp(token, words[j].alien) == 0) {
                // Word found, print translation
                printf("%s ", words[j].english);
                found = 1;
                break;
            }
        }

        // If word not found, print original word
        if (!found) {
            printf("%s ", token);
        }

        // Get next token
        token = strtok(NULL, " ");
    }

    printf("\n");

    return 0;
}