//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: Dennis Ritchie
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100
#define DICTIONARY_SIZE 10

// Function to translate a word
void translateWord(char *word, char *translated) {
    int i, j = 0;
    int len = strlen(word);
    
    // Simple rules for alien language
    for (i = 0; i < len; i++) {
        if (tolower(word[i]) == 'a') translated[j++] = 'u';
        else if (tolower(word[i]) == 'e') translated[j++] = 'i';
        else if (tolower(word[i]) == 'i') translated[j++] = 'o';
        else if (tolower(word[i]) == 'o') translated[j++] = 'a';
        else if (tolower(word[i]) == 'u') translated[j++] = 'e';
        else translated[j++] = word[i];  // Keep the consonant unchanged
    }
    translated[j] = '\0';  // Null terminate the translated word
}

// Function to translate a sentence
void translateSentence(char *sentence, char *translatedSentence) {
    char word[MAX_LENGTH];
    char translatedWord[MAX_LENGTH];
    int i = 0, j = 0;
    
    while (1) {
        // Extract words from the sentence
        while (sentence[i] != '\0' && !isspace(sentence[i])) {
            word[j++] = sentence[i++];
        }
        word[j] = '\0';  // Null terminate the word
        j = 0;  // Reset index for the next word
        
        // Translate the word
        translateWord(word, translatedWord);
        
        // Append translated word to the final translated sentence
        strcat(translatedSentence, translatedWord);
        if (sentence[i] == '\0') break;  // End of the sentence
        translatedSentence[strlen(translatedSentence)] = ' ';  // Add space
        i++;  // Skip the space
    }
}

int main() {
    char sentence[MAX_LENGTH];
    char translatedSentence[MAX_LENGTH] = "";

    printf("Enter a sentence in English (max 100 characters): ");
    fgets(sentence, sizeof(sentence), stdin);
    
    // Remove newline character that fgets adds
    sentence[strcspn(sentence, "\n")] = 0;

    // Translate the input sentence to alien language
    translateSentence(sentence, translatedSentence);
    
    printf("Translated Sentence in Alien Language: %s\n", translatedSentence);

    return 0;
}