//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LENGTH 256
#define MAX_WORDS 50
#define MAX_WORD_LENGTH 20

// Function declarations
char* translateWord(const char* word);
void translateSentence(const char* sentence);
void displayInstructions();

int main() {
    char input[MAX_INPUT_LENGTH];

    displayInstructions();

    while (1) {
        printf("Enter a sentence to translate (or type 'exit' to quit): ");
        fgets(input, MAX_INPUT_LENGTH, stdin);
        
        // Remove newline character at the end if present
        input[strcspn(input, "\n")] = 0; 

        // Exit condition
        if (strcmp(input, "exit") == 0) {
            printf("Exiting the Cat Language Translator. Purrs! 🐾\n");
            break;
        }

        translateSentence(input);
    }

    return 0;
}

// Function to display instructions to the user
void displayInstructions() {
    printf("Welcome to the Cat Language Translator! 🐱\n");
    printf("Translate simple English phrases into Cat Language.\n");
    printf("Type your sentence and press enter. Type 'exit' to end the program.\n");
}

// Function to translate each word into Cat Language
char* translateWord(const char* word) {
    static char translatedWord[MAX_WORD_LENGTH];
    if (strcmp(word, "hello") == 0) {
        strcpy(translatedWord, "meow");
    } else if (strcmp(word, "friend") == 0) {
        strcpy(translatedWord, "feline buddy");
    } else if (strcmp(word, "food") == 0) {
        strcpy(translatedWord, "tasty kibble");
    } else if (strcmp(word, "sleep") == 0) {
        strcpy(translatedWord, "nap time");
    } else {
        // Default case for unmatched words
        snprintf(translatedWord, sizeof(translatedWord), "%sow", word);
    }
    return translatedWord;
}

// Function to translate a complete sentence
void translateSentence(const char* sentence) {
    char* words[MAX_WORDS];
    char* token;
    
    // Prepare to tokenize the input sentence
    char inputCopy[MAX_INPUT_LENGTH];
    strncpy(inputCopy, sentence, MAX_INPUT_LENGTH);
    
    // Tokenize the input sentence into words
    int wordCount = 0;
    token = strtok(inputCopy, " ");
    while (token != NULL && wordCount < MAX_WORDS) {
        words[wordCount++] = token;
        token = strtok(NULL, " ");
    }

    // Translate each word and print the result
    printf("Cat Language Translation: ");
    for (int i = 0; i < wordCount; i++) {
        char* translated = translateWord(words[i]);
        printf("%s ", translated);
    }
    printf("😺\n");
}