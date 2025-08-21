//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: peaceful
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PHRASE_LENGTH 256
#define MAX_WORDS 50

// Function to transform a word into alien language
void transformToAlienLanguage(char *word, char *alienWord) {
    int length = strlen(word);
    alienWord[0] = toupper(word[0]); // Capitalize first letter
    for (int i = 1; i < length; i++) {
        alienWord[i] = tolower(word[i]);
    }
    alienWord[length] = 'a'; // Append an 'a' for alien touch
    alienWord[length + 1] = '\0'; // Null-terminate the string
}

// Function to translate an English phrase into alien language
void translatePhraseToAlien(char *phrase, char *alienPhrase) {
    char *words[MAX_WORDS];
    char *token;
    int wordCount = 0;

    // Tokenize the input phrase
    token = strtok(phrase, " ");
    while (token != NULL && wordCount < MAX_WORDS) {
        words[wordCount++] = token;
        token = strtok(NULL, " ");
    }

    // Translate each word to alien language
    char alienWord[MAX_PHRASE_LENGTH];
    alienPhrase[0] = '\0'; // Initialize alienPhrase
    for (int i = 0; i < wordCount; i++) {
        transformToAlienLanguage(words[i], alienWord);
        strcat(alienPhrase, alienWord);
        if(i < wordCount - 1) {
            strcat(alienPhrase, " "); // Add space between words
        }
    }
}

int main() {
    char phrase[MAX_PHRASE_LENGTH];
    char alienPhrase[MAX_PHRASE_LENGTH];

    printf("Welcome to the Alien Language Translator!\n");
    printf("Please enter a phrase in English (max %d characters): ", MAX_PHRASE_LENGTH - 1);
    fgets(phrase, sizeof(phrase), stdin);
    
    // Remove newline character from fgets input
    phrase[strcspn(phrase, "\n")] = 0; 

    // Translate the phrase
    translatePhraseToAlien(phrase, alienPhrase);
    
    // Display the result
    printf("\nYour phrase in Alien Language:\n%s\n", alienPhrase);
    
    return 0;
}