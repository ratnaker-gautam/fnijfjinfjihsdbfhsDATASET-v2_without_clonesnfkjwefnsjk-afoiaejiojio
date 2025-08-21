//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

#define MAX_ENTRIES 100
#define MAX_KEY_LENGTH 50
#define MAX_VALUE_LENGTH 100

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} KeyValuePair;

typedef struct {
    KeyValuePair entries[MAX_ENTRIES];
    int count;
    pthread_mutex_t lock;
} KeyValueStore;

KeyValueStore store;

void init_store(KeyValueStore *store) {
    store->count = 0;
    pthread_mutex_init(&store->lock, NULL);
}

void destroy_store(KeyValueStore *store) {
    pthread_mutex_destroy(&store->lock);
}

int put(KeyValueStore *store, const char *key, const char *value) {
    pthread_mutex_lock(&store->lock);
    if (store->count >= MAX_ENTRIES) {
        pthread_mutex_unlock(&store->lock);
        return -1; // Store is full
    }

    for (int i = 0; i < store->count; i++) {
        if (strcmp(store->entries[i].key, key) == 0) {
            strcpy(store->entries[i].value, value);
            pthread_mutex_unlock(&store->lock);
            return 0; // Updated existing entry
        }
    }

    // Add new entry
    strcpy(store->entries[store->count].key, key);
    strcpy(store->entries[store->count].value, value);
    store->count++;
    pthread_mutex_unlock(&store->lock);
    return 0; // Successfully added
}

const char* get(KeyValueStore *store, const char *key) {
    pthread_mutex_lock(&store->lock);
    for (int i = 0; i < store->count; i++) {
        if (strcmp(store->entries[i].key, key) == 0) {
            pthread_mutex_unlock(&store->lock);
            return store->entries[i].value; // Found
        }
    }
    pthread_mutex_unlock(&store->lock);
    return NULL; // Not found
}

void* worker_put(void *arg) {
    int index = *(int *)arg;
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];

    snprintf(key, MAX_KEY_LENGTH, "key%d", index);
    snprintf(value, MAX_VALUE_LENGTH, "value%d", index);

    put(&store, key, value);
    return NULL;
}

void* worker_get(void *arg) {
    int index = *(int *)arg;
    char key[MAX_KEY_LENGTH];
    
    snprintf(key, MAX_KEY_LENGTH, "key%d", index);
    const char *value = get(&store, key);

    if (value) {
        printf("Retrieved: %s -> %s\n", key, value);
    } else {
        printf("Key %s not found\n", key);
    }

    return NULL;
}

int main() {
    init_store(&store);

    const int num_operations = 10;
    pthread_t threads[num_operations];
    int indices[num_operations];

    // Launch put threads
    for (int i = 0; i < num_operations; i++) {
        indices[i] = i;
        pthread_create(&threads[i], NULL, worker_put, &indices[i]);
    }

    // Wait for put threads to finish
    for (int i = 0; i < num_operations; i++) {
        pthread_join(threads[i], NULL);
    }

    // Launch get threads
    for (int i = 0; i < num_operations; i++) {
        indices[i] = i;
        pthread_create(&threads[i], NULL, worker_get, &indices[i]);
    }

    // Wait for get threads to finish
    for (int i = 0; i < num_operations; i++) {
        pthread_join(threads[i], NULL);
    }

    destroy_store(&store);
    return 0;
}