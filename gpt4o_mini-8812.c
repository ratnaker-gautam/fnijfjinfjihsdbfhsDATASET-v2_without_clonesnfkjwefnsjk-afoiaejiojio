//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100
#define MAX_WORDS 20

// Function to "catify" a word
const char* catify(const char* word) {
    static char catified[MAX_LENGTH]; // to hold the catified word
    snprintf(catified, sizeof(catified), "%s-catz", word);
    return catified; // Return the catified version of the word
}

void string_to_words(char* str, char** words, int* word_count) {
    char* token = strtok(str, " ");
    *word_count = 0;

    while (token != NULL && *word_count < MAX_WORDS) {
        words[(*word_count)++] = token; // Add token to words array
        token = strtok(NULL, " "); // Get the next token
    }
}

int main() {
    char input[MAX_LENGTH];
    char* words[MAX_WORDS];
    int word_count = 0;

    printf("Welcome to the C Cat Language Translator!\n");
    printf("Please input a sentence in English (max %d characters):\n", MAX_LENGTH);
    
    // Get the user input
    fgets(input, sizeof(input), stdin);
    
    // Remove newline character from input
    input[strcspn(input, "\n")] = 0;

    // Convert the string to words
    string_to_words(input, words, &word_count);

    // Start translating to Cat Language!
    printf("Translating to Cat Language...\n");
    
    for (int i = 0; i < word_count; i++) {
        printf("%s ", catify(words[i])); // Catify each word and print it
    }

    printf("\nMeow! That's your sentence in Cat Language!\n");

    return 0;
}