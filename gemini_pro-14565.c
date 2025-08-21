//GEMINI-pro DATASET v1.0 Category: Alien Language Translator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Galactic Federation Standard Translation Table
const char *alien_to_english[] = {
    "Kree", "Human",
    "Xandar", "Nova",
    "Skrull", "Chitauri",
    "Asgardian", "Celestial",
    "Badoon", "Brood",
    "Kree", "Human",
    "Xandar", "Nova",
    "Skrull", "Chitauri",
    "Asgardian", "Celestial",
    "Badoon", "Brood",
};

// English to Alien Translation Table
const char *english_to_alien[] = {
    "Human", "Kree",
    "Nova", "Xandar",
    "Chitauri", "Skrull",
    "Celestial", "Asgardian",
    "Brood", "Badoon",
    "Human", "Kree",
    "Nova", "Xandar",
    "Chitauri", "Skrull",
    "Celestial", "Asgardian",
    "Brood", "Badoon",
};

// Function to translate from Alien to English
char *alien_to_english_translation(const char *alien_text) {
    char *english_text = malloc(strlen(alien_text) + 1);
    if (english_text == NULL) {
        return NULL;
    }

    int i = 0;
    int j = 0;
    while (alien_text[i] != '\0') {
        j = 0;
        while (strcmp(alien_to_english[j], &alien_text[i]) != 0) {
            j++;
        }
        if (strcmp(alien_to_english[j], &alien_text[i]) == 0) {
            strcpy(&english_text[i], &english_to_alien[j]);
            i += strlen(english_to_alien[j]);
        }
    }

    english_text[i] = '\0';

    return english_text;
}

// Function to translate from English to Alien
char *english_to_alien_translation(const char *english_text) {
    char *alien_text = malloc(strlen(english_text) + 1);
    if (alien_text == NULL) {
        return NULL;
    }

    int i = 0;
    int j = 0;
    while (english_text[i] != '\0') {
        j = 0;
        while (strcmp(english_to_alien[j], &english_text[i]) != 0) {
            j++;
        }
        if (strcmp(english_to_alien[j], &english_text[i]) == 0) {
            strcpy(&alien_text[i], &alien_to_english[j]);
            i += strlen(alien_to_english[j]);
        }
    }

    alien_text[i] = '\0';

    return alien_text;
}

// Main function
int main() {
    // Initialize the Galactic Federation Language Translator
    char alien_text[] = "Kree Xandar Skrull";
    char *english_text = alien_to_english_translation(alien_text);
    printf("Alien Text: %s\n", alien_text);
    printf("English Translation: %s\n", english_text);
    free(english_text);

    // Initialize the Earthling Language Translator
    char english_text1[] = "Human Nova Celestial";
    char *alien_text1 = english_to_alien_translation(english_text1);
    printf("English Text: %s\n", english_text1);
    printf("Alien Translation: %s\n", alien_text1);
    free(alien_text1);

    return 0;
}