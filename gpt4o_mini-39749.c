//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_READERS 5
#define MAX_PAGE_SIZE 256
#define BOOK_SIZE 10
#define MESSAGE_SIZE 512

char *book[BOOK_SIZE];
int currentPage = 0;

pthread_mutex_t pageLock;
pthread_mutex_t messageLock;

typedef struct {
    int readerId;
    char message[MESSAGE_SIZE];
} Reader;

void *reader_thread(void *arg) {
    Reader *reader = (Reader *)arg;

    while (1) {
        pthread_mutex_lock(&pageLock);
        
        if (currentPage < BOOK_SIZE) {
            printf("Reader %d is reading page %d: %s\n", reader->readerId, currentPage + 1, book[currentPage]);
        } else {
            pthread_mutex_unlock(&pageLock);
            break; // End of book
        }
        
        pthread_mutex_unlock(&pageLock);
        
        // Simulate chat
        printf("Reader %d, enter your message (or type 'exit' to leave): ", reader->readerId);
        fgets(reader->message, MESSAGE_SIZE, stdin);
        reader->message[strcspn(reader->message, "\n")] = 0; // Remove newline
        
        if (strcmp(reader->message, "exit") == 0) {
            printf("Reader %d has exited the room.\n", reader->readerId);
            break;
        }
        
        pthread_mutex_lock(&messageLock);
        printf("Reader %d says: %s\n", reader->readerId, reader->message);
        pthread_mutex_unlock(&messageLock);
        
        pthread_mutex_lock(&pageLock);
        currentPage++;
        pthread_mutex_unlock(&pageLock);
    }
    
    return NULL;
}

void initialize_book() {
    for (int i = 0; i < BOOK_SIZE; i++) {
        book[i] = (char *)malloc(MAX_PAGE_SIZE);
        snprintf(book[i], MAX_PAGE_SIZE, "Content of page %d", i + 1);
    }
}

void free_book() {
    for (int i = 0; i < BOOK_SIZE; i++) {
        free(book[i]);
    }
}

int main() {
    pthread_t readers[MAX_READERS];
    Reader reader_data[MAX_READERS];

    pthread_mutex_init(&pageLock, NULL);
    pthread_mutex_init(&messageLock, NULL);
    
    initialize_book();

    for (int i = 0; i < MAX_READERS; i++) {
        reader_data[i].readerId = i + 1;
        pthread_create(&readers[i], NULL, reader_thread, (void *)&reader_data[i]);
    }

    // Wait for all readers to finish
    for (int i = 0; i < MAX_READERS; i++) {
        pthread_join(readers[i], NULL);
    }

    free_book();
    pthread_mutex_destroy(&pageLock);
    pthread_mutex_destroy(&messageLock);
    
    printf("All readers have finished reading.\n");
    return 0;
}