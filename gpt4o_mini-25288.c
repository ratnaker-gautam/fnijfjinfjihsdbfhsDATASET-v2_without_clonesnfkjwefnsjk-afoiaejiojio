//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_INPUT_SIZE 256
#define MAX_OUTPUT_SIZE 256

// Structure to hold the translation data
typedef struct {
    char input[MAX_INPUT_SIZE];
    char output[MAX_OUTPUT_SIZE];
} TranslationData;

// Function prototypes
void* translate_to_alien(void* arg);
void print_translation(const char* input, const char* output);

// Alien language translation logic
const char* alien_dictionary[] = {
    "hello", "greetings",
    "world", "universe",
    "friend", "comrade",
    "cat", "felinor",
    "dog", "caninor",
    // Add more translations here
};

#define DICTIONARY_SIZE (sizeof(alien_dictionary) / sizeof(alien_dictionary[0]) / 2)

// Translation function
void* translate_to_alien(void* arg) {
    TranslationData* data = (TranslationData*)arg;

    // Clear output buffer
    strcpy(data->output, "");

    // Split input into words and translate
    char* token = strtok(data->input, " ");
    while (token != NULL) {
        int found = 0;
        for (int i = 0; i < DICTIONARY_SIZE; i++) {
            if (strcmp(token, alien_dictionary[i*2]) == 0) {
                strcat(data->output, alien_dictionary[i*2 + 1]);
                strcat(data->output, " ");
                found = 1;
                break;
            }
        }
        if (!found) {
            strcat(data->output, token);
            strcat(data->output, " "); // Keep original if not found
        }
        token = strtok(NULL, " ");
    }

    // Remove trailing space
    data->output[strlen(data->output) - 1] = '\0';
    
    // Print the translation
    print_translation(data->input, data->output);
    return NULL;
}

void print_translation(const char* input, const char* output) {
    printf("Original: %s\n", input);
    printf("Translated: %s\n", output);
}

int main() {
    pthread_t thread;
    TranslationData data;

    while (1) {
        printf("Enter a phrase to translate (type 'exit' to quit): ");
        fgets(data.input, MAX_INPUT_SIZE, stdin);
        // Remove newline character from the input
        data.input[strcspn(data.input, "\n")] = '\0';

        if (strcmp(data.input, "exit") == 0) {
            break;
        }

        // Create a thread for translation
        pthread_create(&thread, NULL, translate_to_alien, (void*)&data);
        pthread_detach(thread); // Detach to not wait for thread to finish
    }

    printf("Exiting the translator. Goodbye!\n");
    return 0;
}