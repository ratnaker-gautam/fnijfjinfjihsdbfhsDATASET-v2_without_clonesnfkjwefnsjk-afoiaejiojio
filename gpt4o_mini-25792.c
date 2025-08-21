//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>

#define MAX_RECORDS 100
#define INDEX_SIZE 50
#define QUERY_SIZE 10
#define THREAD_COUNT 5

typedef struct {
    int data[MAX_RECORDS];
    int count;
} RecordSet;

typedef struct {
    int key;
    int recordIndex;
} IndexEntry;

typedef struct {
    IndexEntry entries[INDEX_SIZE];
    int count;
} Index;

RecordSet records;
Index indexTable;

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void initialize_records() {
    records.count = MAX_RECORDS;
    for (int i = 0; i < records.count; i++) {
        records.data[i] = rand() % 1000; // Assign random integers
    }
}

void create_index() {
    indexTable.count = 0;
    for (int i = 0; i < records.count; i++) {
        if (indexTable.count < INDEX_SIZE) {
            indexTable.entries[indexTable.count].key = records.data[i];
            indexTable.entries[indexTable.count].recordIndex = i;
            indexTable.count++;
        }
    }
}

void* query_record(void* arg) {
    int key = *((int*)arg);
    free(arg); // Free the memory allocated for the key

    pthread_mutex_lock(&mutex);
    for (int i = 0; i < indexTable.count; i++) {
        if (indexTable.entries[i].key == key) {
            printf("Found record with key %d at index %d: Value = %d\n",
                   key, indexTable.entries[i].recordIndex,
                   records.data[indexTable.entries[i].recordIndex]);
            pthread_mutex_unlock(&mutex);
            return NULL;
        }
    }
    printf("Record with key %d not found.\n", key);
    pthread_mutex_unlock(&mutex);
    return NULL;
}

int main() {
    srand(time(NULL));
    initialize_records();
    create_index();

    pthread_t threads[THREAD_COUNT];
    for (int i = 0; i < THREAD_COUNT; i++) {
        int* key = malloc(sizeof(int));
        *key = rand() % 1000; // Generate a random key to search
        pthread_create(&threads[i], NULL, query_record, key);
    }

    // Wait for all threads to complete
    for (int i = 0; i < THREAD_COUNT; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}