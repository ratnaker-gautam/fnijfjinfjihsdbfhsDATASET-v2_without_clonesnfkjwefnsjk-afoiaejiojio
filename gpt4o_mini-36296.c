//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum lengths for the input and translations
#define MAX_LENGTH 1000
#define CAT_WORDS 20

// Structure to hold Cat language translations
struct Translation {
    char english[MAX_LENGTH];
    char cat[CAT_WORDS][MAX_LENGTH];
};

// Function to initialize the translation table
void initTranslations(struct Translation *translations) {
    // Basic translations from English to Cat Language
    strcpy(translations[0].english, "Hello");
    strcpy(translations[0].cat[0], "Meow");

    strcpy(translations[1].english, "Goodbye");
    strcpy(translations[1].cat[0], "Mew");

    strcpy(translations[2].english, "Food");
    strcpy(translations[2].cat[0], "Purr");
    
    strcpy(translations[3].english, "Water");
    strcpy(translations[3].cat[0], "Hiss");

    strcpy(translations[4].english, "Friend");
    strcpy(translations[4].cat[0], "Yowl");

    strcpy(translations[5].english, "Play");
    strcpy(translations[5].cat[0], "Chirp");

    strcpy(translations[6].english, "Love");
    strcpy(translations[6].cat[0], "Rumble");

    strcpy(translations[7].english, "Home");
    strcpy(translations[7].cat[0], "Paw");

    strcpy(translations[8].english, "Help");
    strcpy(translations[8].cat[0], "Scratch");

    strcpy(translations[9].english, "Sleep");
    strcpy(translations[9].cat[0], "Snore");

    strcpy(translations[10].english, "Yes");
    strcpy(translations[10].cat[0], "Meow meow");

    strcpy(translations[11].english, "No");
    strcpy(translations[11].cat[0], "Mew mew");

    // More words can be added as required
}

// Function to translate from English to Cat Language
void translateToCat(char *input, struct Translation *translations, int numWords) {
    char *token = strtok(input, " ");
    printf("Cat Language Translation:\n");
    
    while (token != NULL) {
        int translated = 0;
        
        for (int i = 0; i < numWords; i++) {
            if (strcasecmp(token, translations[i].english) == 0) {
                printf("%s ", translations[i].cat[0]);
                translated = 1;
                break;
            }
        }
        
        if (!translated) {
            printf("[Unknown word: %s] ", token);
        }

        token = strtok(NULL, " ");
    }
    
    printf("\n");
}

// Main function
int main() {
    struct Translation translations[CAT_WORDS];
    char input[MAX_LENGTH];

    initTranslations(translations);

    printf("Enter a sentence in English (max %d characters):\n", MAX_LENGTH - 1);
    fgets(input, MAX_LENGTH, stdin);

    // Remove trailing newline character from input
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }

    translateToCat(input, translations, CAT_WORDS);

    return 0;
}