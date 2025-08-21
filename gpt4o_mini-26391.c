//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

// Function to translate a single English word to Cat Language
const char* translateToCatLanguage(const char* word) {
    static char translated[MAX_WORD_LENGTH + 3];
    
    // Simple translation rules
    if (strcmp(word, "hello") == 0) {
        sprintf(translated, "meow");
    } else if (strcmp(word, "friend") == 0) {
        sprintf(translated, "furry");
    } else if (strcmp(word, "cat") == 0) {
        sprintf(translated, "purr");
    } else if (strcmp(word, "dog") == 0) {
        sprintf(translated, "woof");
    } else if (strcmp(word, "love") == 0) {
        sprintf(translated, "paws");
    } else if (strcmp(word, "happy") == 0) {
        sprintf(translated, "purrfect");
    } else if (strcmp(word, "sad") == 0) {
        sprintf(translated, "meowww");
    } else if (strcmp(word, "food") == 0) {
        sprintf(translated, "noms");
    } else {
        // Default case, just add 'meow' which is cat-like
        sprintf(translated, "%smeow", word);
    }
    
    return translated;
}

// Function to split a sentence into words
void splitIntoWords(const char* sentence, char words[MAX_WORDS][MAX_WORD_LENGTH], int* wordCount) {
    char* tempSentence = strdup(sentence);
    char* token = strtok(tempSentence, " ");
    *wordCount = 0;
    
    while (token != NULL && *wordCount < MAX_WORDS) {
        strcpy(words[*wordCount], token);
        (*wordCount)++;
        token = strtok(NULL, " ");
    }
    free(tempSentence);
}

// Main function
int main() {
    char sentence[256];
    char words[MAX_WORDS][MAX_WORD_LENGTH];
    int wordCount = 0;
    
    printf("Welcome to the Cat Language Translator!\n");
    printf("Please enter a sentence in English (max 255 characters): ");
    fgets(sentence, sizeof(sentence), stdin);
    
    // Remove newline character from fgets
    sentence[strcspn(sentence, "\n")] = 0;
    
    splitIntoWords(sentence, words, &wordCount);

    printf("The sentence in Cat Language is:\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s ", translateToCatLanguage(words[i]));
    }
    
    printf("\nThank you for using the Cat Language Translator!\n");
    
    return 0;
}