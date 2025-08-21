//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_INPUT 255
#define MAX_TRANSLATIONS 100

// Structure to hold translation data
typedef struct {
    char original;
    const char *translation;
} Translation;

// Global array for translations
Translation translations[MAX_TRANSLATIONS];
int translation_count = 0;

// Mutex for thread synchronization
pthread_mutex_t mutex;

// Function for translating a single character
void *translate_char(void *arg) {
    char input_char = *((char *)arg);
    char *output_str = (char *)malloc(20);  // Allocate memory for translation

    pthread_mutex_lock(&mutex);
    for (int i = 0; i < translation_count; i++) {
        if (translations[i].original == input_char) {
            snprintf(output_str, 20, "%s ", translations[i].translation);
            pthread_mutex_unlock(&mutex);
            return (void *)output_str;
        }
    }
    pthread_mutex_unlock(&mutex);
    
    // If no translation found, return the original character
    snprintf(output_str, 20, "%c ", input_char);
    return (void *)output_str;
}

// Function for initializing translations
void initialize_translations() {
    translations[translation_count++] = (Translation){'a', "meow"};
    translations[translation_count++] = (Translation){'b', "purr"};
    translations[translation_count++] = (Translation){'c', "hiss"};
    translations[translation_count++] = (Translation){'d', "mew"};
    translations[translation_count++] = (Translation){'e', "rrrr"};
    translations[translation_count++] = (Translation){'f', "nya"};
    translations[translation_count++] = (Translation){'g', "murmur"};
    translations[translation_count++] = (Translation){'h', "meowmeow"};
    translations[translation_count++] = (Translation){' ', " "};  // Space remains space
}

// Main function
int main() {
    char input[MAX_INPUT];
    pthread_t threads[MAX_INPUT];

    // Initialize mutex
    pthread_mutex_init(&mutex, NULL);
    initialize_translations();

    printf("Enter a string in English to translate to Cat Language: ");
    fgets(input, MAX_INPUT, stdin);
    
    // Remove newline character from the input
    input[strcspn(input, "\n")] = 0;

    printf("Translating...\n");
    
    // Create threads for translation
    for (int i = 0; input[i] != '\0'; i++) {
        pthread_create(&threads[i], NULL, translate_char, (void *)&input[i]);
    }

    // Wait for threads to finish and collect translations
    char *translated_output = (char *)malloc(MAX_INPUT * 20);  // Allocate bigger buffer
    translated_output[0] = '\0';
    
    for (int i = 0; input[i] != '\0'; i++) {
        void *result;
        pthread_join(threads[i], &result);
        strcat(translated_output, (char *)result);
        free(result);  // Free the individual thread result
    }

    printf("Cat Language Translation: %s\n", translated_output);

    // Cleanup
    free(translated_output);
    pthread_mutex_destroy(&mutex);
    
    return 0;
}