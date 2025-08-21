//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

#define DIARY_ENTRIES 10
#define MAX_ENTRY_LENGTH 256

typedef struct {
    char *entry;
    int len;
} diary_entry_t;

typedef struct {
    pthread_mutex_t mutex;
    pthread_cond_t cond;
    diary_entry_t entries[DIARY_ENTRIES];
    int head, tail;
} diary_t;

void init_diary(diary_t *d) {
    pthread_mutex_init(&d->mutex, NULL);
    pthread_cond_init(&d->cond, NULL);
    int i;
    for (i = 0; i < DIARY_ENTRIES; i++) {
        d->entries[i].entry = NULL;
        d->entries[i].len = 0;
    }
    d->head = 0;
    d->tail = 0;
}

void add_entry(diary_t *d, char *entry) {
    pthread_mutex_lock(&d->mutex);
    if (d->tail == DIARY_ENTRIES) {
        pthread_cond_signal(&d->cond);
    }
    d->entries[d->tail].entry = entry;
    d->entries[d->tail].len = strlen(entry);
    d->tail++;
    pthread_mutex_unlock(&d->mutex);
}

void read_entry(diary_t *d, char **entry) {
    pthread_mutex_lock(&d->mutex);
    while (d->head == d->tail) {
        pthread_cond_wait(&d->cond, &d->mutex);
    }
    *entry = d->entries[d->head].entry;
    d->head++;
    pthread_mutex_unlock(&d->mutex);
}

int main() {
    diary_t d;
    init_diary(&d);

    char *entries[5] = {"Hello", "World", "This", "Is", "A", "Test"};
    int i;
    for (i = 0; i < 5; i++) {
        add_entry(&d, entries[i]);
    }

    char *entry;
    read_entry(&d, &entry);
    printf("Read entry: %s\n", entry);

    return 0;
}