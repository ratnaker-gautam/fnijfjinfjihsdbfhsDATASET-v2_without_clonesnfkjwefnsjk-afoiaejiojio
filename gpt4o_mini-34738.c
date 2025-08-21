//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 256
#define MAX_CACHE 50

typedef struct {
    char english[MAX_INPUT];
    char catLanguage[MAX_INPUT];
} TranslationCache;

TranslationCache cache[MAX_CACHE];
int cacheCount = 0;

// Function to translate an English phrase to 'cat language'
void translateToCatLanguage(char *input, char *output) {
    if (strcmp(input, "hello") == 0) {
        strcpy(output, "meow");
    } else if (strcmp(input, "food") == 0) {
        strcpy(output, "fishy");
    } else if (strcmp(input, "play") == 0) {
        strcpy(output, "pounce");
    } else if (strcmp(input, "sleep") == 0) {
        strcpy(output, "nap nap");
    } else {
        strcpy(output, "unknown sound");
    }
}

// Function to add a new translation to the cache
void addToCache(char *english, char *catLanguage) {
    if (cacheCount < MAX_CACHE) {
        strcpy(cache[cacheCount].english, english);
        strcpy(cache[cacheCount].catLanguage, catLanguage);
        cacheCount++;
    } else {
        printf("Cache is full! Cannot store more translations.\n");
    }
}

// Function to search for a cached translation
char *getCachedTranslation(char *input) {
    for (int i = 0; i < cacheCount; i++) {
        if (strcmp(cache[i].english, input) == 0) {
            return cache[i].catLanguage;
        }
    }
    return NULL;
}

// Function to display the futuristic user interface
void displayInterface() {
    printf("*******************************************\n");
    printf("*** Welcome to the Cat Language Translator ***\n");
    printf("*******************************************\n");
}

// Main function
int main() {
    char input[MAX_INPUT];
    char output[MAX_INPUT];
    char *cachedTranslation;

    displayInterface();

    while (1) {
        printf("Enter an English phrase (type 'exit' to quit): ");
        fgets(input, MAX_INPUT, stdin);
        input[strcspn(input, "\n")] = 0; // Remove the newline character

        if (strcmp(input, "exit") == 0) {
            break;
        }

        // Check if the translation exists in cache
        cachedTranslation = getCachedTranslation(input);
        if (cachedTranslation) {
            printf("Cat Language Translation (cached): %s\n", cachedTranslation);
        } else {
            translateToCatLanguage(input, output);
            printf("Cat Language Translation: %s\n", output);

            // Add to cache
            if (strcmp(output, "unknown sound") != 0) {
                addToCache(input, output);
                printf("Translation stored in cache!\n");
            }
        }
    }

    printf("Thank you for using the Cat Language Translator! Goodbye.\n");
    return 0;
}