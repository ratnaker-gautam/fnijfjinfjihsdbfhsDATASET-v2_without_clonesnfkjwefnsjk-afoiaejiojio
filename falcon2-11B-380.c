//Falcon2-11B DATASET v1.0 Category: Spell checking ; Style: ephemeral
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LENGTH 1000
#define MAX_WORD_LENGTH 20

int main() {
    // Declare an array of words
    char words[MAX_LENGTH][MAX_WORD_LENGTH];
    
    // Read in words from the user
    printf("Enter a list of words (one word per line): ");
    fgets(words[0], MAX_WORD_LENGTH, stdin);
    fgets(words[1], MAX_WORD_LENGTH, stdin);
    fgets(words[2], MAX_WORD_LENGTH, stdin);
    //... and so on
    
    int num_words = 3; // number of words entered
    
    // Declare an array of spellings
    char spellings[MAX_LENGTH][MAX_WORD_LENGTH];
    
    // Read in spellings from the user
    printf("Enter a list of spellings (one word per line): ");
    fgets(spellings[0], MAX_WORD_LENGTH, stdin);
    fgets(spellings[1], MAX_WORD_LENGTH, stdin);
    fgets(spellings[2], MAX_WORD_LENGTH, stdin);
    //... and so on
    
    int num_spellings = 3; // number of spellings entered
    
    // Check each word against its spelling
    for (int i = 0; i < num_words; i++) {
        int length = strlen(words[i]);
        for (int j = 0; j < length; j++) {
            if (!isalpha(words[i][j])) {
                printf("Word %d: %s is not a valid word\n", i+1, words[i]);
            }
        }
        printf("Word %d: %s\n", i+1, words[i]);
    }
    
    // Check each spelling against its word
    for (int i = 0; i < num_spellings; i++) {
        int length = strlen(spellings[i]);
        for (int j = 0; j < length; j++) {
            if (!isalpha(spellings[i][j])) {
                printf("Spelling %d: %s is not a valid word\n", i+1, spellings[i]);
            }
        }
        printf("Spelling %d: %s\n", i+1, spellings[i]);
    }
    
    return 0;
}