//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>

// Mutex to protect the shared word count
pthread_mutex_t mutex;

// Shared word count
int word_count = 0;

// Thread function to count the words in a file
void* count_words(void* arg) {
    // Get the file name from the argument
    char* file_name = (char*)arg;

    // Open the file
    FILE* file = fopen(file_name, "r");
    if (file == NULL) {
        perror("Error opening file");
        pthread_exit(NULL);
    }

    // Read the file line by line
    char line[1024];
    while (fgets(line, sizeof(line), file)) {
        // Tokenize the line into words
        char* token = strtok(line, " ");
        while (token != NULL) {
            // Increment the word count
            pthread_mutex_lock(&mutex);
            word_count++;
            pthread_mutex_unlock(&mutex);

            // Get the next token
            token = strtok(NULL, " ");
        }
    }

    // Close the file
    fclose(file);

    // Exit the thread
    pthread_exit(NULL);
}

int main(int argc, char* argv[]) {
    // Check if the number of arguments is correct
    if (argc < 2) {
        printf("Usage: %s <file1> <file2> ... <fileN>\n", argv[0]);
        return 1;
    }

    // Initialize the mutex
    pthread_mutex_init(&mutex, NULL);

    // Create a thread for each file
    pthread_t threads[argc - 1];
    for (int i = 1; i < argc; i++) {
        pthread_create(&threads[i - 1], NULL, count_words, argv[i]);
    }

    // Wait for all threads to finish
    for (int i = 1; i < argc; i++) {
        pthread_join(threads[i - 1], NULL);
    }

    // Print the total word count
    printf("Total word count: %d\n", word_count);

    // Destroy the mutex
    pthread_mutex_destroy(&mutex);

    return 0;
}