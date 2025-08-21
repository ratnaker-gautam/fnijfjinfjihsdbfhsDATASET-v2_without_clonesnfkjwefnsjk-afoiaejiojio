//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Entry structure
typedef struct {
    int id;
    char *title;
    char *content;
    time_t timestamp;
} Entry;

// Diary structure
typedef struct {
    pthread_mutex_t lock;
    Entry *entries;
    int num_entries;
} Diary;

// Create a new diary
Diary *diary_create() {
    Diary *diary = malloc(sizeof(Diary));
    pthread_mutex_init(&diary->lock, NULL);
    diary->entries = NULL;
    diary->num_entries = 0;
    return diary;
}

// Add an entry to the diary
void diary_add_entry(Diary *diary, Entry *entry) {
    pthread_mutex_lock(&diary->lock);
    diary->entries = realloc(diary->entries, sizeof(Entry) * (diary->num_entries + 1));
    diary->entries[diary->num_entries] = *entry;
    diary->num_entries++;
    pthread_mutex_unlock(&diary->lock);
}

// Remove an entry from the diary
void diary_remove_entry(Diary *diary, int id) {
    pthread_mutex_lock(&diary->lock);
    for (int i = 0; i < diary->num_entries; i++) {
        if (diary->entries[i].id == id) {
            for (int j = i; j < diary->num_entries - 1; j++) {
                diary->entries[j] = diary->entries[j + 1];
            }
            diary->num_entries--;
            break;
        }
    }
    pthread_mutex_unlock(&diary->lock);
}

// Get an entry from the diary
Entry *diary_get_entry(Diary *diary, int id) {
    pthread_mutex_lock(&diary->lock);
    for (int i = 0; i < diary->num_entries; i++) {
        if (diary->entries[i].id == id) {
            pthread_mutex_unlock(&diary->lock);
            return &diary->entries[i];
        }
    }
    pthread_mutex_unlock(&diary->lock);
    return NULL;
}

// List all entries in the diary
void diary_list_entries(Diary *diary) {
    pthread_mutex_lock(&diary->lock);
    for (int i = 0; i < diary->num_entries; i++) {
        printf("%d %s %s\n", diary->entries[i].id, diary->entries[i].title, diary->entries[i].content);
    }
    pthread_mutex_unlock(&diary->lock);
}

// Destroy the diary
void diary_destroy(Diary *diary) {
    pthread_mutex_destroy(&diary->lock);
    for (int i = 0; i < diary->num_entries; i++) {
        free(diary->entries[i].title);
        free(diary->entries[i].content);
    }
    free(diary->entries);
    free(diary);
}

// Thread function to add an entry to the diary
void *thread_add_entry(void *args) {
    Diary *diary = (Diary *)args;
    Entry entry;
    entry.id = rand() % 1000;
    entry.title = malloc(256);
    sprintf(entry.title, "Entry %d", entry.id);
    entry.content = malloc(512);
    sprintf(entry.content, "This is entry %d.", entry.id);
    entry.timestamp = time(NULL);
    diary_add_entry(diary, &entry);
    return NULL;
}

// Thread function to remove an entry from the diary
void *thread_remove_entry(void *args) {
    Diary *diary = (Diary *)args;
    int id = rand() % 1000;
    diary_remove_entry(diary, id);
    return NULL;
}

// Thread function to list all entries in the diary
void *thread_list_entries(void *args) {
    Diary *diary = (Diary *)args;
    diary_list_entries(diary);
    return NULL;
}

int main() {
    // Create a diary
    Diary *diary = diary_create();

    // Create threads to add, remove, and list entries
    pthread_t threads[10];
    for (int i = 0; i < 10; i++) {
        pthread_create(&threads[i], NULL, thread_add_entry, diary);
    }
    for (int i = 0; i < 10; i++) {
        pthread_create(&threads[i], NULL, thread_remove_entry, diary);
    }
    for (int i = 0; i < 10; i++) {
        pthread_create(&threads[i], NULL, thread_list_entries, diary);
    }

    // Wait for all threads to finish
    for (int i = 0; i < 10; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy the diary
    diary_destroy(diary);

    return 0;
}