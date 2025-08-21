//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <stdbool.h>
#include <pthread.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 1000

typedef struct {
    char entry[MAX_ENTRY_LENGTH];
    time_t timestamp;
} Entry;

Entry entries[MAX_ENTRIES];
int num_entries = 0;

pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

void add_entry(char* entry) {
    pthread_mutex_lock(&lock);
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Maximum number of entries reached.\n");
        pthread_mutex_unlock(&lock);
        return;
    }
    strncpy(entries[num_entries].entry, entry, MAX_ENTRY_LENGTH);
    entries[num_entries].timestamp = time(NULL);
    num_entries++;
    pthread_mutex_unlock(&lock);
}

void list_entries() {
    pthread_mutex_lock(&lock);
    for (int i = 0; i < num_entries; i++) {
        printf("%s - %s\n", ctime(&entries[i].timestamp), entries[i].entry);
    }
    pthread_mutex_unlock(&lock);
}

void search_entries(char* keyword) {
    pthread_mutex_lock(&lock);
    for (int i = 0; i < num_entries; i++) {
        if (strstr(entries[i].entry, keyword)) {
            printf("%s - %s\n", ctime(&entries[i].timestamp), entries[i].entry);
        }
    }
    pthread_mutex_unlock(&lock);
}

int main() {
    srand(time(NULL));

    add_entry("Hello, world!");
    add_entry("This is my first entry.");

    list_entries();

    search_entries("entry");

    return 0;
}