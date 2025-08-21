//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
#define MAX_SENTENCE_LENGTH 1000

void toCatLanguage(char *word, char *translated) {
    // Simple rules for translation
    if (strcmp(word, "cat") == 0) {
        strcpy(translated, "meow");
    } else if (strcmp(word, "dog") == 0) {
        strcpy(translated, "woof");
    } else {
        // Add a simple suffix for the "Cat Language"
        sprintf(translated, "%s-purr", word);
    }
}

void translateSentence(char *sentence, char *translatedSentence) {
    char *word;
    char translated[MAX_WORD_LENGTH];
    char tempSentence[MAX_SENTENCE_LENGTH] = "";
    
    // Tokenizing the sentence into words
    word = strtok(sentence, " ");
    while (word != NULL) {
        // Translate each word into Cat Language
        toCatLanguage(word, translated);
       
        // Append the translated word to the temporary sentence
        strcat(tempSentence, translated);
        strcat(tempSentence, " ");  // Adding space between words
        
        // Get the next word
        word = strtok(NULL, " ");
    }
    
    // Copy the translated sentence to the output
    strcpy(translatedSentence, tempSentence);
}

int main() {
    char inputSentence[MAX_SENTENCE_LENGTH];
    char translatedSentence[MAX_SENTENCE_LENGTH];
    
    printf("Welcome to the Cat Language Translator!\n");
    printf("Please enter a sentence in English (type 'exit' to quit): \n");

    while (1) {
        printf("> ");
        fgets(inputSentence, sizeof(inputSentence), stdin);
        
        // Remove newline character from input
        inputSentence[strcspn(inputSentence, "\n")] = 0;

        if (strcmp(inputSentence, "exit") == 0) {
            break;
        }

        // Translate the input sentence
        translateSentence(inputSentence, translatedSentence);
        
        // Display the translated sentence
        printf("In Cat Language: %s\n", translatedSentence);
    }
    
    printf("Thank you for using the Cat Language Translator! Goodbye.\n");
    return 0;
}