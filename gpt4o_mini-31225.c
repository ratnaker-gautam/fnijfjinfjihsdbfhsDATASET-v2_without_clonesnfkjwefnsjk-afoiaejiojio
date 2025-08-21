//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: complete
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function prototypes
void translateToAlien(char *input);
void displayInstructions();
void convertWord(char *word, char *translatedWord);
int isWordValid(char *word);
void toLowerCase(char *str);

// Dictionary for the translation
struct Dictionary {
    char *english;
    char *alien;
};

// Sample dictionary entries
struct Dictionary dict[] = {
    {"hello", "zargoth"},
    {"world", "blorx"},
    {"love", "flerb"},
    {"friend", "kreeb"},
    {"food", "snarb"},
    {"water", "glorp"},
    {"help", "vort"},
    {"code", "wizzle"},
    {"computer", "zaxth"},
    {"language", "quorb"}
};

// The total number of words in the dictionary
#define DICT_SIZE (sizeof(dict) / sizeof(dict[0]))

int main() {
    char input[256];
    
    displayInstructions();
    
    while (1) {
        printf("\nEnter a phrase to translate (or 'exit' to quit): ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0;  // Remove newline character
        
        if (strcmp(input, "exit") == 0) {
            break;
        }
        
        translateToAlien(input);
    }
    
    return 0;
}

// Function to display instructions to users
void displayInstructions() {
    printf("Welcome to the Alien Language Translator!\n");
    printf("Translate common English phrases into a fictional alien language.\n");
    printf("Type 'exit' to end the program.\n");
}

// Function to translate the input phrase into alien language
void translateToAlien(char *input) {
    char *word;
    char translatedWord[50];
    
    // Convert input string to lower case for uniformity
    toLowerCase(input);
    
    // Use strtok to break the input into words
    word = strtok(input, " ");
    
    printf("Alien Translation: ");
    
    // Translate each word
    while (word != NULL) {
        if (isWordValid(word)) {
            convertWord(word, translatedWord);
            printf("%s ", translatedWord);
        } else {
            printf("%s ", word); // If word is not in the dictionary, leave it as is
        }
        word = strtok(NULL, " ");
    }
    printf("\n");
}

// Function to convert English words to alien using a dictionary
void convertWord(char *word, char *translatedWord) {
    for (int i = 0; i < DICT_SIZE; i++) {
        if (strcmp(word, dict[i].english) == 0) {
            strcpy(translatedWord, dict[i].alien);
            return;
        }
    }
    // If not found, echo original word back
    strcpy(translatedWord, word);
}

// Function to check if the word exists in the dictionary
int isWordValid(char *word) {
    for (int i = 0; i < DICT_SIZE; i++) {
        if (strcmp(word, dict[i].english) == 0) {
            return 1; // Word exists
        }
    }
    return 0; // Word does not exist
}

// Function to convert a string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}