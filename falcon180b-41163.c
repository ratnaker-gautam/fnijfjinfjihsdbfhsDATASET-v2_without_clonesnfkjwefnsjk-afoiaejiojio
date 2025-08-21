//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_KEY_SIZE 100
#define MAX_VALUE_SIZE 1000
#define MAX_THREADS 10
#define MAX_INDEX_SIZE 10000

typedef struct {
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];
} record_t;

typedef struct {
    pthread_mutex_t lock;
    int count;
    record_t records[MAX_INDEX_SIZE];
} index_t;

void *index_thread(void *arg) {
    index_t *index = (index_t *) arg;
    char *key = (char *) malloc(MAX_KEY_SIZE);
    char *value = (char *) malloc(MAX_VALUE_SIZE);
    int key_size, value_size;

    while (1) {
        pthread_mutex_lock(&index->lock);
        key_size = scanf("%s", key);
        value_size = scanf("%s", value);
        if (key_size == EOF || value_size == EOF) {
            break;
        }
        if (index->count >= MAX_INDEX_SIZE) {
            pthread_mutex_unlock(&index->lock);
            printf("Index is full.\n");
            continue;
        }
        strncpy(index->records[index->count].key, key, MAX_KEY_SIZE);
        strncpy(index->records[index->count].value, value, MAX_VALUE_SIZE);
        index->count++;
        pthread_mutex_unlock(&index->lock);
    }

    free(key);
    free(value);
    return NULL;
}

void search_index(index_t *index, char *key) {
    int i;
    pthread_mutex_lock(&index->lock);
    for (i = 0; i < index->count; i++) {
        if (strcmp(index->records[i].key, key) == 0) {
            printf("%s: %s\n", key, index->records[i].value);
            pthread_mutex_unlock(&index->lock);
            return;
        }
    }
    pthread_mutex_unlock(&index->lock);
    printf("Key not found.\n");
}

int main() {
    index_t index;
    pthread_t threads[MAX_THREADS];
    int i;

    index.count = 0;
    pthread_mutex_init(&index.lock, NULL);

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, index_thread, &index);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    while (1) {
        char key[MAX_KEY_SIZE];
        printf("Enter key to search: ");
        scanf("%s", key);
        search_index(&index, key);
    }

    return 0;
}