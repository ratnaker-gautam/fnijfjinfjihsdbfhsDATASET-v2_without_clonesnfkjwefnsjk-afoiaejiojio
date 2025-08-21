//GPT-4o-mini DATASET v1.0 Category: Digital Diary ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_LENGTH 256

typedef struct {
    char entries[MAX_ENTRIES][MAX_LENGTH];
    int count;
    pthread_mutex_t mutex;
} Diary;

Diary diary;

void* add_entry(void* arg) {
    char entry[MAX_LENGTH];
    printf("Enter your diary entry: ");
    fgets(entry, sizeof(entry), stdin);
    
    pthread_mutex_lock(&diary.mutex);
    
    if (diary.count < MAX_ENTRIES) {
        strncpy(diary.entries[diary.count], entry, MAX_LENGTH);
        diary.count++;
        printf("Entry added.\n");
    } else {
        printf("Diary is full. Cannot add more entries.\n");
    }
    
    pthread_mutex_unlock(&diary.mutex);
    return NULL;
}

void* view_entries(void* arg) {
    pthread_mutex_lock(&diary.mutex);
    
    if (diary.count == 0) {
        printf("No entries in the diary.\n");
    } else {
        printf("Diary Entries:\n");
        for (int i = 0; i < diary.count; i++) {
            printf("%d: %s", i + 1, diary.entries[i]);
        }
    }
    
    pthread_mutex_unlock(&diary.mutex);
    return NULL;
}

void* menu(void* arg) {
    int choice;
    while (1) {
        printf("\n--- Digital Diary Menu ---\n");
        printf("1. Add Entry\n");
        printf("2. View Entries\n");
        printf("3. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar();  // Clear the newline character
        
        switch (choice) {
            case 1: {
                pthread_t add_thread;
                pthread_create(&add_thread, NULL, add_entry, NULL);
                pthread_detach(add_thread);
                break;
            }
            case 2: {
                pthread_t view_thread;
                pthread_create(&view_thread, NULL, view_entries, NULL);
                pthread_detach(view_thread);
                break;
            }
            case 3:
                printf("Exiting diary...\n");
                return NULL;
            default:
                printf("Invalid choice, please try again.\n");
        }
    }
}

int main() {
    diary.count = 0;
    pthread_mutex_init(&diary.mutex, NULL);

    pthread_t menu_thread;
    pthread_create(&menu_thread, NULL, menu, NULL);
    pthread_join(menu_thread, NULL);

    pthread_mutex_destroy(&diary.mutex);
    return 0;
}