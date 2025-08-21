//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 256
#define SYNONYM_COUNT 3

void toUpperCase(char *str);
void reverseString(char *str);
void replaceWords(char *str, char *target, char *replacement);
void displayMenu();
void enhancePhrase(char *phrase);

int main() {
    char phrase[MAX_LENGTH];

    printf("Welcome to the Phrase Enhancer!\n");
    printf("Please enter a phrase (max %d characters): ", MAX_LENGTH - 1);
    
    fgets(phrase, MAX_LENGTH, stdin);
    
    // Remove newline character from the end of the phrase
    phrase[strcspn(phrase, "\n")] = 0;

    enhancePhrase(phrase);

    return 0;
}

void enhancePhrase(char *phrase) {
    char *words[SYNONYM_COUNT] = {"happy", "sad", "light"};
    char *synonyms[SYNONYM_COUNT] = {"joyful", "sorrowful", "bright"};

    printf("\nOriginal Phrase: %s\n", phrase);
    
    // Convert to uppercase
    toUpperCase(phrase);
    printf("Uppercase Phrase: %s\n", phrase);

    // Reverse the phrase
    reverseString(phrase);
    printf("Reversed Phrase: %s\n", phrase);

    // Replace certain words with synonyms
    for (int i = 0; i < SYNONYM_COUNT; i++) {
        replaceWords(phrase, words[i], synonyms[i]);
    }
    printf("Enhanced Phrase: %s\n", phrase);
}

void toUpperCase(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = toupper(str[i]);
    }
}

void reverseString(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - 1 - i];
        str[len - 1 - i] = temp;
    }
}

void replaceWords(char *str, char *target, char *replacement) {
    char buffer[MAX_LENGTH];
    char *pos;

    // Allocate enough space for the replaced phrase
    int targetLen = strlen(target);
    int replacementLen = strlen(replacement);
   
    buffer[0] = '\0'; // Start with an empty buffer

    while ((pos = strstr(str, target)) != NULL) {
        // Copy characters from the original string to the buffer
        strncat(buffer, str, pos - str);
        // Append the replacement word
        strcat(buffer, replacement);
        // Move the pointer forward in the original string
        str = pos + targetLen;
    }
    
    // Append the remainder of the original string
    strcat(buffer, str);
    
    // Copy the buffer back to the original string
    strcpy(str, buffer);
}