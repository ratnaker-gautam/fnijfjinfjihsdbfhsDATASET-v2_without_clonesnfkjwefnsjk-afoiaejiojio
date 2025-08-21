//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_INPUT 256
#define MAX_TRANSLATION 512
#define NUM_WORDS 5

const char *dictionary[NUM_WORDS][2] = {
    {"hello", "glorak"},
    {"world", "zenthil"},
    {"cat", "frylek"},
    {"dog", "vornish"},
    {"friend", "quroth"}
};

typedef struct {
    char input[MAX_INPUT];
    char output[MAX_TRANSLATION];
} TranslationTask;

void* translate(void* arg) {
    TranslationTask* task = (TranslationTask*)arg;
    for (int i = 0; i < NUM_WORDS; ++i) {
        char* word_position = strstr(task->input, dictionary[i][0]);
        while (word_position) {
            strncpy(word_position, dictionary[i][1], strlen(dictionary[i][1]));
            strcpy(word_position + strlen(dictionary[i][1]), word_position + strlen(dictionary[i][0]));
            word_position = strstr(task->input, dictionary[i][0]);
        }
    }
    strcpy(task->output, task->input);
    return NULL;
}

void getInput(TranslationTask* task) {
    printf("Enter an English phrase (type 'exit' to quit): ");
    fgets(task->input, MAX_INPUT, stdin);
    task->input[strcspn(task->input, "\n")] = '\0';  // Remove trailing newline
}

void printTranslation(const char* output) {
    printf("Translated to Alien Language: %s\n", output);
}

int main() {
    TranslationTask task;
    pthread_t translator_thread;

    while (1) {
        getInput(&task);
        if (strcmp(task.input, "exit") == 0) {
            printf("Exiting the Alien Language Translator. Farewell!\n");
            break;
        }

        // Create a new thread to handle the translation
        if (pthread_create(&translator_thread, NULL, translate, (void*)&task) != 0) {
            fprintf(stderr, "Failed to create thread\n");
            return 1;
        }

        // Wait for the translation thread to finish
        pthread_join(translator_thread, NULL);
        printTranslation(task.output);
    }

    return 0;
}