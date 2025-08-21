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
} Entry;

Entry entries[MAX_ENTRIES];
int num_entries = 0;

pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

void add_entry(const char* text) {
    pthread_mutex_lock(&lock);

    time_t now = time(NULL);
    struct tm* tm = localtime(&now);
    char timestamp_str[32];
    strftime(timestamp_str, sizeof(timestamp_str), "%Y-%m-%d %H:%M:%S", tm);

    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Maximum number of entries reached.\n");
        pthread_mutex_unlock(&lock);
        return;
    }

    strncpy(entries[num_entries].text, text, MAX_ENTRY_LENGTH);
    entries[num_entries].timestamp = now;

    num_entries++;

    pthread_mutex_unlock(&lock);
}

void list_entries() {
    pthread_mutex_lock(&lock);

    printf("=== Digital Diary ===\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s (%s)\n", entries[i].text, ctime(&entries[i].timestamp));
    }

    pthread_mutex_unlock(&lock);
}

int main() {
    srand(time(NULL));

    add_entry("Hello, world!");
    add_entry("This is my first diary entry.");

    list_entries();

    return 0;
}