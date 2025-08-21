//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_INPUT 100
#define MAX_OUTPUT 200
#define THREAD_COUNT 5

// Structure to hold the input string and its translation
typedef struct {
    char input[MAX_INPUT];
    char output[MAX_OUTPUT];
} TranslationTask;

void* translate_to_cat_language(void* arg) {
    TranslationTask* task = (TranslationTask*)arg;
    char* cat_speak = task->input;

    // Simple "translation" algorithm (for demonstration)
    // Convert vowels to 'meow' and append '-nyan' to words.
    char translated[MAX_OUTPUT] = "";
    const char* token = strtok(cat_speak, " ");
    
    while(token != NULL) {
        strcat(translated, "meow-");
        strcat(translated, token);
        strcat(translated, "-nyan ");
        token = strtok(NULL, " ");
    }

    // Copy translated text into output
    strcpy(task->output, translated);
    return NULL;
}

int main() {
    pthread_t threads[THREAD_COUNT];
    TranslationTask tasks[THREAD_COUNT];
    int task_count = 0;

    printf("Welcome to the Cat Language Translator!\n");
    printf("Type sentences in English to translate. Type 'exit' to quit.\n");

    while(1) {
        printf("Enter sentence %d (or type 'exit'):\n", task_count + 1);
        fgets(tasks[task_count].input, MAX_INPUT, stdin);
        
        // Remove newline character from input
        tasks[task_count].input[strcspn(tasks[task_count].input, "\n")] = '\0';

        // Check if user wants to exit
        if (strcmp(tasks[task_count].input, "exit") == 0) {
            break;
        }

        // Create thread for translation
        if (pthread_create(&threads[task_count], NULL, translate_to_cat_language, (void*)&tasks[task_count]) != 0) {
            fprintf(stderr, "Error creating thread for sentence %d\n", task_count + 1);
            return EXIT_FAILURE;
        }

        task_count++;
        if (task_count >= THREAD_COUNT) {
            // Wait for threads to finish
            for (int i = 0; i < THREAD_COUNT; i++) {
                pthread_join(threads[i], NULL);
                printf("Translation for '%s': %s\n", tasks[i].input, tasks[i].output);
            }
            task_count = 0; // Reset for new batch
        }
    }

    // Wait for remaining threads to finish
    for (int i = 0; i < task_count; i++) {
        pthread_join(threads[i], NULL);
        printf("Translation for '%s': %s\n", tasks[i].input, tasks[i].output);
    }

    printf("Thank you for using the Cat Language Translator! Goodbye!\n");
    return EXIT_SUCCESS;
}