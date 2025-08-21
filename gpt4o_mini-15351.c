//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_INPUT 100
#define MAX_TRANSLATED 100
#define NUM_TRANSLATIONS 5

// A structure to hold translation data.
typedef struct {
    char *inputPhrase;
    char translatedPhrase[MAX_TRANSLATED];
} TranslationData;

// Sample translation dictionary from English to "Alien Language"
const char *dictionary[NUM_TRANSLATIONS][2] = {
    {"hello", "bloop"},
    {"world", "zorp"},
    {"alien", "floop"},
    {"language", "wubwub"},
    {"translate", "gleepglorp"}
};

// Function to translate a phrase into Alien Language
void *translate(void *data) {
    TranslationData *transData = (TranslationData *)data;
    strcpy(transData->translatedPhrase, ""); // Clear previous translation

    char *token = strtok(transData->inputPhrase, " ");
    while (token != NULL) {
        int found = 0; // Flag to check if word found
        for (int i = 0; i < NUM_TRANSLATIONS; i++) {
            if (strcmp(token, dictionary[i][0]) == 0) {
                strcat(transData->translatedPhrase, dictionary[i][1]);
                strcat(transData->translatedPhrase, " "); // Add space
                found = 1; // Word was found in dictionary
                break;
            }
        }
        if (!found) {
            strcat(transData->translatedPhrase, token); // If not found, keep the original
            strcat(transData->translatedPhrase, " "); // Add space
        }
        token = strtok(NULL, " ");
    }
    return NULL; // Return from thread
}

int main() {
    pthread_t threads[MAX_INPUT];
    TranslationData transData[MAX_INPUT];
    int threadCount = 0;

    printf("Welcome to the Alien Language Translator!\n");
    printf("Enter phrases to translate (type 'exit' to quit):\n");
    
    while (1) {
        char input[MAX_INPUT];
        printf("> ");
        fgets(input, MAX_INPUT, stdin);
        input[strcspn(input, "\n")] = 0; // Remove trailing newline
        
        if (strcmp(input, "exit") == 0) {
            break; // Break if user types 'exit'
        }

        // Prepare translation data
        transData[threadCount].inputPhrase = strdup(input);

        // Create a new thread for translation
        if (pthread_create(&threads[threadCount], NULL, translate, (void *)&transData[threadCount]) != 0) {
            fprintf(stderr, "Error creating thread\n");
            continue;
        }
        
        threadCount++;
        
        // Wait for each thread to finish before starting new ones to prevent overloading
        for (int i = 0; i < threadCount; i++) {
            pthread_join(threads[i], NULL);
            printf("Original: %s\nTranslated: %s\n", transData[i].inputPhrase, transData[i].translatedPhrase);
            free(transData[i].inputPhrase); // Free the dynamically allocated memory
        }
        threadCount = 0; // Reset thread count for the next batch of translations
    }
    
    printf("Thank you for using the Alien Language Translator!\n");
    return 0;
}