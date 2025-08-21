//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function declarations
void welcomeMessage();
void translateWord(const char *word);
void translateSentence(const char *sentence);
void happyGoodbye();

const char *alienWords[][2] = {
    {"hello", "greetor"},
    {"friend", "shmoozle"},
    {"happy", "glesh"},
    {"world", "plorpt"},
    {"love", "zingle"},
    {"code", "gobble"},
    {"computer", "fuzzmuff"},
    {"language", "wiggle"},
    {"happy", "jazzle"},
    {"fantastic", "blorp"}
};

#define DICTIONARY_SIZE (sizeof(alienWords) / sizeof(alienWords[0]))

int main() {
    welcomeMessage();

    char sentence[256];
    printf("Enter a sentence with words like 'hello', 'friend', and 'happy':\n");
    fgets(sentence, sizeof(sentence), stdin);
    
    // Remove newline character from string
    size_t len = strlen(sentence);
    if (len > 0 && sentence[len - 1] == '\n') {
        sentence[len - 1] = '\0';
    }

    translateSentence(sentence);
    happyGoodbye();
    
    return 0;
}

void welcomeMessage() {
    printf("🌟 Welcome to the Happy Alien Language Translator! 🌟\n");
    printf("Transform your words into cheerful alien talk!\n");
    printf("Let's get started and have fun with languages! 🚀\n\n");
}

void translateWord(const char *word) {
    for (size_t i = 0; i < DICTIONARY_SIZE; i++) {
        if (strcmp(word, alienWords[i][0]) == 0) {
            printf("%s ", alienWords[i][1]);
            return;
        }
    }
    printf("%s ", word); // If no translation found, return the original word
}

void translateSentence(const char *sentence) {
    printf("\nHere’s your sentence in Alien language:\n");
    
    char *token = strtok(sentence, " ");
    
    while (token != NULL) {
        translateWord(token);
        token = strtok(NULL, " ");
    }
    
    printf("\n✨ Translation Complete! Enjoy your alien conversation! ✨\n");
}

void happyGoodbye() {
    printf("\nThank you for using the Happy Alien Language Translator! 💖\n");
    printf("Keep smiling, keep coding, and stay curious! 😊\n");
    printf("Until next time, farewell! 🪐\n");
}