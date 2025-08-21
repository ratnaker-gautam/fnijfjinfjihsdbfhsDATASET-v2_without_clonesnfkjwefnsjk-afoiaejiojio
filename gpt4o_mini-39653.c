//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define NUM_FAIRIES 5
#define NUM_BOOKS 20
#define MAX_BOOKS_PER_FAIRY 5

int books[NUM_BOOKS];
pthread_mutex_t library_mutex;
int fairy_books[NUM_FAIRIES] = {0};

void* fairy_function(void* arg) {
    int fairy_id = *(int*)arg;
    printf("Fairy %d: Ready to organize books!\n", fairy_id);

    for (int i = 0; i < MAX_BOOKS_PER_FAIRY; i++) {
        pthread_mutex_lock(&library_mutex);

        // Check if there are books available to organize
        int book_index = -1;
        for (int j = 0; j < NUM_BOOKS; j++) {
            if (books[j] == 0) {
                book_index = j;
                break;
            }
        }

        if (book_index != -1) {
            // Take a book
            books[book_index] = 1; // Mark it as collected
            printf("Fairy %d: Organizing book %d!\n", fairy_id, book_index);
            fairy_books[fairy_id]++;
            usleep(rand() % 300000); // Simulate time taken to organize

            printf("Fairy %d: Finished organizing book %d!\n", fairy_id, book_index);
        } else {
            printf("Fairy %d: No more books to organize!\n", fairy_id);
            pthread_mutex_unlock(&library_mutex);
            break;
        }

        pthread_mutex_unlock(&library_mutex);
    }

    return NULL;
}

int main() {
    srand(time(NULL));
    
    // Initialize the books as unorganized (0)
    for (int i = 0; i < NUM_BOOKS; i++) {
        books[i] = 0; // 0 means the book is unorganized
    }

    pthread_t fairies[NUM_FAIRIES];
    int fairy_ids[NUM_FAIRIES];

    // Initialize mutex
    pthread_mutex_init(&library_mutex, NULL);

    // Create fairy threads
    for (int i = 0; i < NUM_FAIRIES; i++) {
        fairy_ids[i] = i;
        pthread_create(&fairies[i], NULL, fairy_function, &fairy_ids[i]);
    }

    // Wait for all fairies to finish their tasks
    for (int i = 0; i < NUM_FAIRIES; i++) {
        pthread_join(fairies[i], NULL);
    }

    // Print the report of organized books
    printf("\nFinal Report:\n");
    for (int i = 0; i < NUM_FAIRIES; i++) {
        printf("Fairy %d organized %d books.\n", i, fairy_books[i]);
    }

    // Cleanup
    pthread_mutex_destroy(&library_mutex);

    return 0;
}