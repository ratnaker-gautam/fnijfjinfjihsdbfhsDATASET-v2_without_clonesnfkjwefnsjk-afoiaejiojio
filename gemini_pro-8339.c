//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

// Structure to store word and its count
typedef struct word_count {
    char *word;
    int count;
} word_count;

// Mutex to protect shared data
pthread_mutex_t mutex;

// Array of word counts
word_count *word_counts;

// Number of words in the array
int num_words;

// Function to compare two word counts
int compare_word_counts(const void *a, const void *b) {
    word_count *wc1 = (word_count *)a;
    word_count *wc2 = (word_count *)b;
    return strcmp(wc1->word, wc2->word);
}

// Function to count the occurrences of a word in a file
void *count_words(void *arg) {
    // Get the file name from the argument
    char *file_name = (char *)arg;

    // Open the file
    FILE *file = fopen(file_name, "r");
    if (file == NULL) {
        perror("fopen");
        pthread_exit(NULL);
    }

    // Read the file line by line
    char line[1024];
    while (fgets(line, sizeof(line), file)) {
        // Tokenize the line into words
        char *word = strtok(line, " ");
        while (word != NULL) {
            // Convert the word to lowercase
            for (int i = 0; i < strlen(word); i++) {
                word[i] = tolower(word[i]);
            }

            // Lock the mutex
            pthread_mutex_lock(&mutex);

            // Find the word in the array of word counts
            word_count *wc = bsearch(word, word_counts, num_words, sizeof(word_count), compare_word_counts);

            // If the word is not found, add it to the array
            if (wc == NULL) {
                word_counts = realloc(word_counts, (num_words + 1) * sizeof(word_count));
                wc = &word_counts[num_words];
                wc->word = strdup(word);
                wc->count = 0;
                num_words++;
            }

            // Increment the count of the word
            wc->count++;

            // Unlock the mutex
            pthread_mutex_unlock(&mutex);

            // Get the next word
            word = strtok(NULL, " ");
        }
    }

    // Close the file
    fclose(file);

    // Exit the thread
    pthread_exit(NULL);
}

// Main function
int main(int argc, char *argv[]) {
    // Initialize the mutex
    pthread_mutex_init(&mutex, NULL);

    // Allocate memory for the array of word counts
    word_counts = malloc(sizeof(word_count));
    num_words = 0;

    // Create a thread for each file
    pthread_t threads[argc - 1];
    for (int i = 1; i < argc; i++) {
        pthread_create(&threads[i - 1], NULL, count_words, argv[i]);
    }

    // Join all threads
    for (int i = 1; i < argc; i++) {
        pthread_join(threads[i - 1], NULL);
    }

    // Sort the array of word counts
    qsort(word_counts, num_words, sizeof(word_count), compare_word_counts);

    // Print the word counts
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    // Free the memory allocated for the array of word counts
    for (int i = 0; i < num_words; i++) {
        free(word_counts[i].word);
    }
    free(word_counts);

    // Destroy the mutex
    pthread_mutex_destroy(&mutex);

    return 0;
}