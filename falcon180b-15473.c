//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_KEYS 100

typedef struct {
    int key;
    int value;
} Record;

typedef struct {
    Record records[MAX_KEYS];
    int numRecords;
} Database;

void* threadFunction(void* arg) {
    Database* db = (Database*) arg;
    int i;

    for (i = 0; i < db->numRecords; i++) {
        printf("Thread %d: Key = %d, Value = %d\n", pthread_self(), db->records[i].key, db->records[i].value);
    }

    return NULL;
}

int main() {
    int i;
    pthread_t threads[MAX_THREADS];
    Database db;
    Record record;

    db.numRecords = 0;

    // Add records to the database
    for (i = 0; i < MAX_KEYS; i++) {
        record.key = i;
        record.value = i * 2;
        db.records[i] = record;
        db.numRecords++;
    }

    // Create threads to access the database
    for (i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, threadFunction, (void*) &db);
    }

    // Join threads
    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}