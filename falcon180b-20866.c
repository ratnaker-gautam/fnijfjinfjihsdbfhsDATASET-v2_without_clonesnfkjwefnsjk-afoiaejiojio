//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <pthread.h>

#define MAX_KEY_SIZE 64
#define MAX_VALUE_SIZE 256
#define MAX_THREADS 10

typedef struct {
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];
} Record;

typedef struct {
    Record *records;
    int size;
    int capacity;
} Table;

void *table_thread(void *arg) {
    Table *table = (Table *) arg;
    int i;
    for (i = 0; i < table->size; i++) {
        printf("%s %s\n", table->records[i].key, table->records[i].value);
    }
    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    int i, j;
    Table table;

    table.records = (Record *) malloc(MAX_THREADS * sizeof(Record));
    table.size = 0;
    table.capacity = MAX_THREADS;

    for (i = 0; i < MAX_THREADS; i++) {
        sprintf(table.records[i].key, "key_%d", i);
        sprintf(table.records[i].value, "value_%d", i);
        table.size++;
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, table_thread, (void *) &table);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    free(table.records);
    return 0;
}