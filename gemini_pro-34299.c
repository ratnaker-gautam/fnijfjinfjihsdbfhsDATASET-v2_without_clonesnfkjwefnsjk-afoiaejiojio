//GEMINI-pro DATASET v1.0 Category: Ebook reader ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Mutex to protect shared data
pthread_mutex_t mutex;

// Condition variable to signal when data is ready
pthread_cond_t cond;

// Book data
char *book;
int book_len;

// Thread function to read a book
void *read_book(void *arg) {
    // Acquire the lock
    pthread_mutex_lock(&mutex);

    // Wait for the data to be ready
    pthread_cond_wait(&cond, &mutex);

    // Read the book
    for (int i = 0; i < book_len; i++) {
        printf("%c", book[i]);
    }

    // Release the lock
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    // Initialize the mutex and condition variable
    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&cond, NULL);

    // Read the book from a file
    FILE *fp = fopen("book.txt", "r");
    if (fp == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    fseek(fp, 0, SEEK_END);
    book_len = ftell(fp);
    rewind(fp);

    book = malloc(book_len);
    if (book == NULL) {
        perror("Error allocating memory");
        return EXIT_FAILURE;
    }

    fread(book, 1, book_len, fp);
    fclose(fp);

    // Create a thread to read the book
    pthread_t thread;
    pthread_create(&thread, NULL, read_book, NULL);

    // Signal that the data is ready
    pthread_mutex_lock(&mutex);
    pthread_cond_signal(&cond);
    pthread_mutex_unlock(&mutex);

    // Wait for the thread to finish
    pthread_join(thread, NULL);

    // Destroy the mutex and condition variable
    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&cond);

    // Free the book data
    free(book);

    return EXIT_SUCCESS;
}