//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>

#define NUM_THREADS 2

typedef struct {
    char name[50];
    char message[100];
    int thread_id;
} LoveLetter;

void* sendLoveLetter(void* arg) {
    LoveLetter* letter = (LoveLetter*) arg;
  
    printf("Thread %d: Writing a letter to my beloved %s...\n", letter->thread_id, letter->name);
    sleep(1);
  
    printf("Thread %d: %s, I cherish your existence like the stars cherish the night sky.\n", 
        letter->thread_id, letter->name);
    strcpy(letter->message, "My heart beats for you, forever and a day.");
    
    printf("Thread %d: Sending my words...\n", letter->thread_id);
    sleep(1);
  
    printf("Thread %d: My love, here are my feelings:\n", letter->thread_id);
    printf("Thread %d: \"%s\"\n", letter->thread_id, letter->message);
  
    printf("Thread %d: With all my love,\n", letter->thread_id);
    printf("Thread %d: Cherished Suitor\n\n", letter->thread_id);

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    LoveLetter letters[NUM_THREADS];

    // Initialize love letters
    strcpy(letters[0].name, "Juliet");
    letters[0].thread_id = 1;
    strcpy(letters[1].name, "Romeo");
    letters[1].thread_id = 2;

    // Create threads to send love letters
    for (int i = 0; i < NUM_THREADS; ++i) {
        if (pthread_create(&threads[i], NULL, sendLoveLetter, (void*)&letters[i]) != 0) {
            fprintf(stderr, "Error creating thread\n");
            return 1;
        }
    }

    // Wait for threads to finish
    for (int i = 0; i < NUM_THREADS; ++i) {
        pthread_join(threads[i], NULL);
    }

    printf("Both love letters have been sent, with hearts overflowing with affection!\n");
    return 0;
}