//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define MAX_ENTRIES 100

struct entry {
    time_t timestamp;
    char message[256];
};

struct entry entries[MAX_ENTRIES];
int num_entries = 0;

pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

void add_entry(char* message) {
    time_t now = time(NULL);
    struct tm* tm = localtime(&now);
    char timestamp_str[64];
    strftime(timestamp_str, sizeof(timestamp_str), "%Y-%m-%d %H:%M:%S", tm);

    pthread_mutex_lock(&lock);
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: maximum number of entries reached.\n");
        pthread_mutex_unlock(&lock);
        return;
    }

    strncpy(entries[num_entries].message, message, sizeof(entries[num_entries].message) - 1);
    entries[num_entries].timestamp = now;
    num_entries++;

    printf("Entry added: %s\n", entries[num_entries - 1].message);
    pthread_mutex_unlock(&lock);
}

void print_entries() {
    pthread_mutex_lock(&lock);
    printf("Digital Diary:\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s - %s\n", ctime(&entries[i].timestamp), entries[i].message);
    }
    pthread_mutex_unlock(&lock);
}

int main() {
    add_entry("Hello, world!");
    add_entry("This is my first digital diary entry.");

    print_entries();

    return 0;
}