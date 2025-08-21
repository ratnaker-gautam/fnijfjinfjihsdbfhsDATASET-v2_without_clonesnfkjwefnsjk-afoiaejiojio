//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: Ada Lovelace
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function prototype declarations
char* translateToCatLanguage(char *text);
char* replaceWord(char *text, const char *oldWord, const char *newWord);
void makeMeowSound(char *text);

int main() {
    // A set of playful phrases to illustrate the humor behind Cat Language
    char phrases[5][100] = {
        "Hello, how are you?",
        "I love to chase the laser pointer.",
        "Can you feed me some treats?",
        "Time for a nap!",
        "Let's play with a ball of yarn."
    };

    printf("Welcome to the Cat Language Translator!\n");
    printf("Translating common phrases to Cat Language:\n");
    
    for(int i = 0; i < 5; i++) {
        char* catTranslated = translateToCatLanguage(phrases[i]);
        printf("Original: %s\n", phrases[i]);
        printf("Cat Language: %s\n", catTranslated);
        makeMeowSound(catTranslated);
        free(catTranslated); // Remember to free the allocated memory
    }

    return 0;
}

// Function to translate phrases to Cat Language
char* translateToCatLanguage(char *text) {
    // Word replacement for Cat Language
    text = replaceWord(text, "Hello", "Meow");
    text = replaceWord(text, "love", "purr");
    text = replaceWord(text, "chase", "stalk");
    text = replaceWord(text, "feed", "serve");
    text = replaceWord(text, "time", "naptime");
    text = replaceWord(text, "play", "pounce");
    return text;
}

// Function to replace words in the text
char* replaceWord(char *text, const char *oldWord, const char *newWord) {
    char *result; 
    int i, count = 0;
    int newWordlen = strlen(newWord);
    int oldWordlen = strlen(oldWord);
    
    // Count how many times oldWord occurs in the text
    for (i = 0; text[i] != '\0'; i++) {
        if (strstr(&text[i], oldWord) == &text[i]) {
            count++;
            i += oldWordlen - 1; // Advance to the end of the old word
        }
    }

    // Allocate memory for the new string
    result = (char *)malloc(i + count * (newWordlen - oldWordlen) + 1);
    if (!result) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }

    i = 0;
    while (*text) {
        // When the old word is found, replace it with the new word
        if (strstr(text, oldWord) == text) {
            strcpy(&result[i], newWord);
            i += newWordlen;
            text += oldWordlen;
        } else
            result[i++] = *text++;
    }
    result[i] = '\0';
    return result;
}

// Function to make a meow sound based on the cat language phrase
void makeMeowSound(char *text) {
    // Simple sound representation for fun
    printf("Making sounds: %s meows...\n", text);
}