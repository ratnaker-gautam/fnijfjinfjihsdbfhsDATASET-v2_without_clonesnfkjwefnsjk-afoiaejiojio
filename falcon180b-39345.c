//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>
#include <stdbool.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 500

typedef struct {
    char text[MAX_ENTRY_LENGTH];
    time_t timestamp;
} entry_t;

typedef struct {
    entry_t entries[MAX_ENTRIES];
    int num_entries;
    pthread_mutex_t mutex;
} diary_t;

void init_diary(diary_t *d) {
    d->num_entries = 0;
    pthread_mutex_init(&d->mutex, NULL);
}

void add_entry(diary_t *d, const char *text) {
    pthread_mutex_lock(&d->mutex);
    time_t now = time(NULL);
    if (d->num_entries >= MAX_ENTRIES) {
        fprintf(stderr, "Diary is full\n");
        pthread_mutex_unlock(&d->mutex);
        return;
    }
    strncpy(d->entries[d->num_entries].text, text, MAX_ENTRY_LENGTH-1);
    d->entries[d->num_entries].timestamp = now;
    d->num_entries++;
    pthread_mutex_unlock(&d->mutex);
}

void print_diary(const diary_t *d) {
    pthread_mutex_lock(&d->mutex);
    for (int i = 0; i < d->num_entries; i++) {
        printf("%s (%ld)\n", d->entries[i].text, d->entries[i].timestamp);
    }
    pthread_mutex_unlock(&d->mutex);
}

int main() {
    diary_t d;
    init_diary(&d);

    while (true) {
        char text[MAX_ENTRY_LENGTH];
        printf("Enter your thoughts: ");
        fgets(text, MAX_ENTRY_LENGTH, stdin);
        add_entry(&d, text);
        printf("Entry added\n");
    }

    return 0;
}