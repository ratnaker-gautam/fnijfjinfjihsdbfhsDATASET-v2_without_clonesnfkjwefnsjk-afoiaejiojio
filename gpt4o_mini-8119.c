//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

#define MAX_LINES 100
#define LINE_LENGTH 256

// Structure to hold book content and a flag for reading
typedef struct {
    char **lines;
    int totalLines;
    int currentIndex;
    int isLoaded;
    pthread_mutex_t lock;
} EbookReader;

// Function to load the ebook
void* loadEbook(void* arg) {
    EbookReader *reader = (EbookReader*) arg;
    reader->totalLines = 0;
    
    // Simulate loading a book from a file
    reader->lines = malloc(MAX_LINES * sizeof(char*));
    
    if (reader->lines == NULL) {
        perror("Failed to allocate memory for ebook");
        exit(EXIT_FAILURE);
    }
    
    // Simulate reading lines (in real scenario, you would read from a file)
    for (int i = 0; i < MAX_LINES; i++) {
        reader->lines[i] = malloc(LINE_LENGTH);
        sprintf(reader->lines[i], "This is line number %d of the ebook.", i + 1);
        reader->totalLines++;
        sleep(1); // simulate time delay for loading
    }
    
    // Mark that the ebook is loaded
    pthread_mutex_lock(&reader->lock);
    reader->isLoaded = 1;
    pthread_mutex_unlock(&reader->lock);
    
    return NULL;
}

// Function to display the ebook content
void* displayEbook(void* arg) {
    EbookReader *reader = (EbookReader*) arg;
    
    while (1) {
        pthread_mutex_lock(&reader->lock);
        
        // Wait until the ebook is loaded
        if (!reader->isLoaded) {
            pthread_mutex_unlock(&reader->lock);
            continue;
        }
        
        if (reader->currentIndex < reader->totalLines) {
            printf("%s\n", reader->lines[reader->currentIndex]);
            reader->currentIndex++;
        } else {
            printf("End of the ebook. Exiting display.\n");
            pthread_mutex_unlock(&reader->lock);
            break;
        }
        
        pthread_mutex_unlock(&reader->lock);
        sleep(2); // simulate time delay for user reading each line
    }

    return NULL;
}

// Function to cleanup the resources
void cleanupEbook(EbookReader *reader) {
    for (int i = 0; i < reader->totalLines; i++) {
        free(reader->lines[i]);
    }
    free(reader->lines);
}

int main() {
    EbookReader reader;
    reader.isLoaded = 0;
    reader.currentIndex = 0;
    pthread_mutex_init(&reader.lock, NULL);

    pthread_t loaderThread, displayThread;

    // Creating the loader thread
    pthread_create(&loaderThread, NULL, loadEbook, (void*)&reader);
    
    // Creating the display thread
    pthread_create(&displayThread, NULL, displayEbook, (void*)&reader);
    
    // Waiting for the threads to finish
    pthread_join(loaderThread, NULL);
    pthread_join(displayThread, NULL);
    
    // Cleanup resources
    cleanupEbook(&reader);
    pthread_mutex_destroy(&reader.lock);

    return 0;
}