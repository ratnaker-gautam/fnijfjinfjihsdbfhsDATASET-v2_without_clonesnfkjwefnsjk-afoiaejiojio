//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 2000

typedef struct {
    char date[20];
    char entry[MAX_ENTRY_LENGTH];
} Entry;

Entry entries[MAX_ENTRIES];
int num_entries = 0;
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

void* add_entry(void* arg) {
    char* entry_text = (char*) arg;
    time_t now = time(NULL);
    struct tm* tm = localtime(&now);
    strftime(entries[num_entries].date, 20, "%Y-%m-%d %H:%M:%S", tm);
    strncpy(entries[num_entries].entry, entry_text, MAX_ENTRY_LENGTH - 1);
    entries[num_entries].entry[MAX_ENTRY_LENGTH - 1] = '\0';
    num_entries++;
    pthread_mutex_unlock(&lock);
    return NULL;
}

void* view_entries(void* arg) {
    int i;
    for (i = 0; i < num_entries; i++) {
        printf("%s: %s\n", entries[i].date, entries[i].entry);
    }
    pthread_mutex_unlock(&lock);
    return NULL;
}

void* delete_entry(void* arg) {
    char* entry_text = (char*) arg;
    int i;
    for (i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].entry, entry_text) == 0) {
            memmove(&entries[i], &entries[i + 1], sizeof(Entry) * (num_entries - i - 1));
            num_entries--;
            break;
        }
    }
    pthread_mutex_unlock(&lock);
    return NULL;
}

int main() {
    pthread_t add_thread, view_thread, delete_thread;

    pthread_create(&add_thread, NULL, add_entry, "Hello, world!");
    pthread_create(&view_thread, NULL, view_entries, NULL);
    pthread_create(&delete_thread, NULL, delete_entry, "Hello, world!");

    pthread_join(add_thread, NULL);
    pthread_join(view_thread, NULL);
    pthread_join(delete_thread, NULL);

    return 0;
}