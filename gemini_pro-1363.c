//GEMINI-pro DATASET v1.0 Category: Alien Language Translator ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the Alien language dictionary
char *alien_dict[] = {
    "gru", "kra", "fri", "tra", "bri",
    "gruk", "frak", "frik", "trak", "brik",
    "grus", "fras", "fris", "tras", "bris",
    "grux", "frax", "frix", "trax", "brix"
};

// Define the Earth language dictionary
char *earth_dict[] = {
    "one", "two", "three", "four", "five",
    "six", "seven", "eight", "nine", "ten"
};

// Function to translate an Alien word to Earth language
char *alien_to_earth(char *alien_word) {
    int i;
    
    // Iterate over the Alien dictionary
    for (i = 0; i < sizeof(alien_dict) / sizeof(char *); i++) {
        // If the alien word matches an entry in the dictionary,
        // return the corresponding Earth word
        if (strcmp(alien_word, alien_dict[i]) == 0) {
            return earth_dict[i];
        }
    }
    
    // If the alien word is not found in the dictionary, return NULL
    return NULL;
}

// Function to translate an Earth word to Alien language
char *earth_to_alien(char *earth_word) {
    int i;
    
    // Iterate over the Earth dictionary
    for (i = 0; i < sizeof(earth_dict) / sizeof(char *); i++) {
        // If the earth word matches an entry in the dictionary,
        // return the corresponding Alien word
        if (strcmp(earth_word, earth_dict[i]) == 0) {
            return alien_dict[i];
        }
    }
    
    // If the earth word is not found in the dictionary, return NULL
    return NULL;
}

// Main function
int main() {
    char alien_word[] = "gruk";
    char earth_word[] = "two";
    
    // Translate the Alien word to Earth language
    char *earth_translation = alien_to_earth(alien_word);
    if (earth_translation != NULL) {
        printf("The Earth translation of '%s' is '%s'\n", alien_word, earth_translation);
    } else {
        printf("The Alien word '%s' is not found in the dictionary\n", alien_word);
    }
    
    // Translate the Earth word to Alien language
    char *alien_translation = earth_to_alien(earth_word);
    if (alien_translation != NULL) {
        printf("The Alien translation of '%s' is '%s'\n", earth_word, alien_translation);
    } else {
        printf("The Earth word '%s' is not found in the dictionary\n", earth_word);
    }
    
    return 0;
}