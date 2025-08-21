//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define DICT_SIZE 1000
#define INPUT_BUFFER 256

// Dictionary of correctly spelled words
const char *dictionary[DICT_SIZE] = {
    "example", "spell", "check", "program", "asynchronous", "linux", "coder", "language",
    "text", "input", "output", "thread", "create", "function", "correct", "word", "test"
};

// Mutex for thread safety
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
int running = 1;  // Flag to control the main loop

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int is_correct_spelling(const char *word) {
    for (int i = 0; i < DICT_SIZE; i++) {
        if (dictionary[i] != NULL && strcmp(word, dictionary[i]) == 0) {
            return 1;  // Found the word in the dictionary
        }
    }
    return 0;  // Not found
}

void *spell_check(void *arg) {
    char *word = (char *)arg;
    
    // Simulating a spell-check with a slight delay
    sleep(1);
    
    pthread_mutex_lock(&mutex);
    if (is_correct_spelling(word)) {
        printf("'%s' is spelled correctly.\n", word);
    } else {
        printf("'%s' is NOT spelled correctly.\n", word);
    }
    pthread_mutex_unlock(&mutex);
    
    free(word);  // Free allocated memory for the word
    return NULL;
}

void handle_input() {
    char input[INPUT_BUFFER];
    
    while (running) {
        printf("Enter a word (or type 'exit' to quit): ");
        fgets(input, INPUT_BUFFER, stdin);
        
        // Remove newline character from input string
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            running = 0;  // Set flag to stop the input thread
            break;
        }

        // Allocate memory for the word and create a thread
        char *word = malloc(MAX_WORD_LENGTH);
        if (word) {
            strcpy(word, input);
            pthread_t thread_id;
            pthread_create(&thread_id, NULL, spell_check, word); // Thread for spell checking
            pthread_detach(thread_id);  // Detach the thread (we don't need to join)
        }
    }
}

int main() {
    printf("Asynchronous Spell Checker\n");
    
    // Initialize the input handling thread
    handle_input();

    printf("Exiting program. Thank you for using the spell checker!\n");
    return 0;
}