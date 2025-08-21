//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 30
#define DICTIONARY_SIZE 10

// Define an array for the alien language dictionary
char *dictionary[DICTIONARY_SIZE][2] = {
    {"hello", "Zarflon"},
    {"world", "Gluptar"},
    {"friend", "Niktar"},
    {"code", "Blorpt"},
    {"language", "Xenthar"},
    {"spaceship", "Vortan"},
    {"computer", "Grivax"},
    {"knowledge", "Derthul"},
    {"universe", "Thaelnar"},
    {"alien", "Ploxar"}
};

// Function to translate an English word to Alien Language
char* translateToAlien(char *word) {
    for (int i = 0; i < DICTIONARY_SIZE; i++) {
        if (strcmp(dictionary[i][0], word) == 0) {
            return dictionary[i][1];
        }
    }
    return "??"; // Return unknown if not found
}

// Function to print the translated sentence
void printTranslatedSentence(char *sentence) {
    char *word = strtok(sentence, " ");
    printf("Translated to Alien Language: ");
    while (word != NULL) {
        printf("%s ", translateToAlien(word));
        word = strtok(NULL, " ");
    }
    printf("\n");
}

// Function to draw a simple artistic representation
void drawAlienArt() {
    printf("      _.._..._.._       \n");
    printf("    .'   .-._.-.  '.     \n");
    printf("   /   .')  |  .'\\  \\    \n");
    printf("   |  |  |   |   |  |    \n");
    printf("    \\  '._|   |.'   /    \n");
    printf("      '._.-' '-._.'       \n");
    printf("      |   |   |   |       \n");
    printf("      |____|___|__|       \n");
}

int main() {
    char input[MAX_WORD_LENGTH * 10];
    
    drawAlienArt(); // Display Alien Art
    
    printf("Enter a sentence in English (max 10 words): ");
    
    // Read the sentence from user input
    fgets(input, sizeof(input), stdin);
    
    // Remove the trailing newline character
    input[strcspn(input, "\n")] = '\0';  
    
    // Print the translated output
    printTranslatedSentence(input);
    
    return 0;
}