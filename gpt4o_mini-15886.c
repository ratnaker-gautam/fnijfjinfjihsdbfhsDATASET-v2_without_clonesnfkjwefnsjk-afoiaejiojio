//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Declare constants for the alien language
#define MAX_LENGTH 256
#define DICTIONARY_SIZE 12

// Function to initialize the alien dictionary
void initializeDictionary(char dictionary[][2][MAX_LENGTH]) {
    strcpy(dictionary[0][0], "hello");    strcpy(dictionary[0][1], "vurth");
    strcpy(dictionary[1][0], "world");    strcpy(dictionary[1][1], "vernt");
    strcpy(dictionary[2][0], "friend");   strcpy(dictionary[2][1], "ibnark");
    strcpy(dictionary[3][0], "goodbye");  strcpy(dictionary[3][1], "kroth");
    strcpy(dictionary[4][0], "please");   strcpy(dictionary[4][1], "shank");
    strcpy(dictionary[5][0], "thank you"); strcpy(dictionary[5][1], "darnuk");
    strcpy(dictionary[6][0], "yes");      strcpy(dictionary[6][1], "agrath");
    strcpy(dictionary[7][0], "no");       strcpy(dictionary[7][1], "nargoth");
    strcpy(dictionary[8][0], "help");     strcpy(dictionary[8][1], "throk");
    strcpy(dictionary[9][0], "love");     strcpy(dictionary[9][1], "kothar");
    strcpy(dictionary[10][0], "home");     strcpy(dictionary[10][1], "zulnark");
    strcpy(dictionary[11][0], "food");     strcpy(dictionary[11][1], "krul");
}

// Function to translate from human language to alien language
void translateToAlien(char *input, char dictionary[][2][MAX_LENGTH]) {
    char *token = strtok(input, " ");
    printf("Alien Translation: ");
    
    while (token != NULL) {
        int found = 0;
        
        for (int i = 0; i < DICTIONARY_SIZE; i++) {
            if (strcmp(token, dictionary[i][0]) == 0) {
                printf("%s ", dictionary[i][1]);
                found = 1;
                break;
            }
        }

        if (!found) {
            // If word is not found, return it as is
            printf("%s ", token);
        }
        
        token = strtok(NULL, " ");
    }
    printf("\n");
}

// Main function
int main() {
    char dictionary[DICTIONARY_SIZE][2][MAX_LENGTH];
    initializeDictionary(dictionary);

    char input[MAX_LENGTH];
    printf("Welcome to the Alien Language Translator!\n");
    
    while (1) {
        printf("Enter a sentence to translate (or type 'exit' to quit): ");
        fgets(input, MAX_LENGTH, stdin);
        
        // Remove newline character at the end if present
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            break;
        }
        
        translateToAlien(input, dictionary);
    }

    printf("Thank you for using the Alien Language Translator! Goodbye!\n");
    return 0;
}