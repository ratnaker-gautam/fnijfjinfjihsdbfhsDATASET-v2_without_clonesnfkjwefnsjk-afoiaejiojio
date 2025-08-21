//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define NUM_THREADS 4

// List of conspiracy theories
char *conspiracy_theories[] = {
    "The moon landing was faked.",
    "Aliens are living among us.",
    "The government is covering up the truth about UFOs.",
    "The Illuminati is a real organization.",
    "The world is flat.",
    "9/11 was an inside job.",
    "The Holocaust never happened.",
    "Climate change is a hoax.",
    "The Beatles were killed and replaced by clones.",
    "Elvis Presley is still alive.",
};

// List of random words
char *random_words[] = {
    "secret", "hidden", "cover-up", "conspiracy", "alien", "UFO", "government", "Illuminati", "flat", "9/11", "Holocaust", "climate change", "Beatles", "Elvis",
};

// Mutex to protect shared data
pthread_mutex_t mutex;

// Function to generate a random conspiracy theory
void *generate_conspiracy_theory(void *arg) {
    // Lock the mutex
    pthread_mutex_lock(&mutex);

    // Generate a random conspiracy theory
    int conspiracy_theory_index = rand() % (sizeof(conspiracy_theories) / sizeof(char *));
    int random_word_index = rand() % (sizeof(random_words) / sizeof(char *));

    // Generate a random number between 1 and 100
    int number = rand() % 100 + 1;

    // Print the conspiracy theory
    printf("%s %s %d", conspiracy_theories[conspiracy_theory_index], random_words[random_word_index], number);

    // Unlock the mutex
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the mutex
    pthread_mutex_init(&mutex, NULL);

    // Create the threads
    pthread_t threads[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, generate_conspiracy_theory, NULL);
    }

    // Join the threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy the mutex
    pthread_mutex_destroy(&mutex);

    return 0;
}