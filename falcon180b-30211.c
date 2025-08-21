//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 1024

typedef struct {
    char text[MAX_ENTRY_LENGTH];
    time_t timestamp;
} entry_t;

entry_t entries[MAX_ENTRIES];
int entry_count = 0;

pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

void add_entry(const char* text) {
    pthread_mutex_lock(&lock);

    time_t now = time(NULL);
    struct tm* tm = localtime(&now);
    char timestamp_str[32];
    strftime(timestamp_str, sizeof(timestamp_str), "%Y-%m-%d %H:%M:%S", tm);

    entry_t new_entry = {
       .text = text,
       .timestamp = now
    };

    if (entry_count >= MAX_ENTRIES) {
        fprintf(stderr, "Error: Maximum number of entries reached.\n");
        pthread_mutex_unlock(&lock);
        return;
    }

    memcpy(&entries[entry_count], &new_entry, sizeof(entry_t));
    entry_count++;

    pthread_mutex_unlock(&lock);
}

void list_entries() {
    pthread_mutex_lock(&lock);

    printf("Timestamp\tEntry\n");
    for (int i = 0; i < entry_count; i++) {
        printf("%s\t%s\n", ctime(&entries[i].timestamp), entries[i].text);
    }

    pthread_mutex_unlock(&lock);
}

int main() {
    add_entry("Hello, world!");
    add_entry("This is my digital diary.");

    list_entries();

    return 0;
}