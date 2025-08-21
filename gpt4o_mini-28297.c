//GPT-4o-mini DATASET v1.0 Category: Digital Diary ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_ENTRY_LENGTH 256
#define MAX_ENTRIES 100

typedef struct DiaryEntry {
    char entry[MAX_ENTRY_LENGTH];
    struct DiaryEntry* next;
} DiaryEntry;

DiaryEntry* head = NULL;
pthread_mutex_t lock;

void* addEntry(void* arg) {
    while (1) {
        char entry[MAX_ENTRY_LENGTH];

        printf("Enter your diary entry (or type 'exit' to stop): ");
        fgets(entry, sizeof(entry), stdin);
        entry[strcspn(entry, "\n")] = 0; // Remove newline character

        if (strcmp(entry, "exit") == 0) {
            break;
        }

        pthread_mutex_lock(&lock);
        DiaryEntry* newEntry = (DiaryEntry*)malloc(sizeof(DiaryEntry));
        if (newEntry == NULL) {
            printf("Memory allocation failed\n");
            pthread_mutex_unlock(&lock);
            continue;
        }
        strcpy(newEntry->entry, entry);
        newEntry->next = head; // Add new entry at the beginning
        head = newEntry;
        pthread_mutex_unlock(&lock);
        
        printf("Diary entry added!\n");
    }
    return NULL;
}

void* viewEntries(void* arg) {
    while (1) {
        pthread_mutex_lock(&lock);
        if (head == NULL) {
            pthread_mutex_unlock(&lock);
            printf("No diary entries to display.\n");
        } else {
            printf("Diary Entries:\n");
            DiaryEntry* current = head;
            while (current != NULL) {
                printf("- %s\n", current->entry);
                current = current->next;
            }
        }
        pthread_mutex_unlock(&lock);
        sleep(5); // Sleep for 5 seconds before refreshing
    }
    return NULL;
}

int main() {
    pthread_t addThread, viewThread;

    // Initialize mutex
    if (pthread_mutex_init(&lock, NULL) != 0) {
        printf("Mutex initialization failed\n");
        return 1;
    }

    // Create threads
    if (pthread_create(&addThread, NULL, addEntry, NULL) != 0) {
        printf("Failed to create add entry thread\n");
        return 1;
    }
    if (pthread_create(&viewThread, NULL, viewEntries, NULL) != 0) {
        printf("Failed to create view entries thread\n");
        return 1;
    }

    // Wait for the add entry thread to finish
    pthread_join(addThread, NULL);
    
    // Cancel the view thread after adding entries is done
    pthread_cancel(viewThread);
    
    // Cleanup
    pthread_mutex_destroy(&lock);

    // Free the memory allocated for diary entries
    while (head != NULL) {
        DiaryEntry* temp = head;
        head = head->next;
        free(temp);
    }

    printf("Diary program ended.\n");

    return 0;
}