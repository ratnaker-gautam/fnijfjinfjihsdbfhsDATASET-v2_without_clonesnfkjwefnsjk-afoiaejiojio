//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: recursive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORD_LENGTH 100
#define MAX_PHRASE_LENGTH 1000

// Function to translate a word into Cat Language
void translateWord(const char *word, char *result) {
    // Translate word by adding " meow" to the end
    strcpy(result, word);
    strcat(result, " meow");
}

// Recursive function to translate each word in the phrase
void translatePhrase(const char *phrase, char *translated, int index) {
    // Base case: If we reach the end of the phrase
    if (phrase[index] == '\0') {
        return; // Nothing more to translate
    }

    // Find the next space to identify the end of the current word
    int start = index;
    while (phrase[index] != ' ' && phrase[index] != '\0') {
        index++;
    }

    // Allocate memory for the current word
    char word[MAX_WORD_LENGTH];
    strncpy(word, &phrase[start], index - start);
    word[index - start] = '\0'; // Null terminate the current word

    // Translate the current word
    char translatedWord[MAX_WORD_LENGTH];
    translateWord(word, translatedWord);

    // Append translated word to the final result with a space
    strcat(translated, translatedWord);
    if (phrase[index] != '\0') {
        strcat(translated, " "); // Add space if not at the end of the phrase
    }

    // Recursive call for the next word
    translatePhrase(phrase, translated, index + 1);
}

int main() {
    char phrase[MAX_PHRASE_LENGTH];
    printf("Enter a phrase to translate into Cat Language: ");
    fgets(phrase, sizeof(phrase), stdin);
    
    // Remove newline character from fgets
    size_t len = strlen(phrase);
    if (len > 0 && phrase[len - 1] == '\n') {
        phrase[len - 1] = '\0';
    }

    char translated[MAX_PHRASE_LENGTH] = "";
    translatePhrase(phrase, translated, 0);

    printf("Cat Language Translation: %s\n", translated);
    return 0;
}