//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <pthread.h>
#include <semaphore.h>

#define DATABASE_SIZE 1000
#define MAX_RECORDS 100

typedef struct record {
    char name[50];
    int age;
} record_t;

typedef struct database {
    record_t records[DATABASE_SIZE];
    int capacity;
    int size;
    pthread_mutex_t mutex;
    pthread_cond_t condition;
} database_t;

void init_database(database_t *db) {
    int i;
    for (i = 0; i < DATABASE_SIZE; i++) {
        db->records[i].name[0] = '\0';
        db->records[i].age = 0;
    }
    db->capacity = DATABASE_SIZE;
    db->size = 0;
    pthread_mutex_init(&db->mutex, NULL);
    pthread_cond_init(&db->condition, NULL);
}

void add_record(database_t *db, char *name, int age) {
    int i;
    pthread_mutex_lock(&db->mutex);
    for (i = 0; i < db->size; i++) {
        if (strcmp(db->records[i].name, name) == 0) {
            // Record already exists, update age
            db->records[i].age = age;
            pthread_cond_signal(&db->condition);
            pthread_mutex_unlock(&db->mutex);
            return;
        }
    }
    // Record does not exist, add it to the end
    strcpy(db->records[db->size].name, name);
    db->records[db->size].age = age;
    db->size++;
    pthread_cond_signal(&db->condition);
    pthread_mutex_unlock(&db->mutex);
}

void read_record(database_t *db, char *name) {
    int i;
    pthread_mutex_lock(&db->mutex);
    for (i = 0; i < db->size; i++) {
        if (strcmp(db->records[i].name, name) == 0) {
            // Found the record, return its age
            printf("Record found: %s, age: %d\n", name, db->records[i].age);
            pthread_mutex_unlock(&db->mutex);
            return;
        }
    }
    // Record not found
    pthread_mutex_unlock(&db->mutex);
    printf("Record not found: %s\n", name);
}

void cleanup(database_t *db) {
    pthread_mutex_destroy(&db->mutex);
    pthread_cond_destroy(&db->condition);
}

int main() {
    database_t db;
    char name[50];
    int age;

    init_database(&db);

    // Add some records
    add_record(&db, "John", 25);
    add_record(&db, "Jane", 30);
    add_record(&db, "Bob", 35);
    add_record(&db, "Alice", 20);

    // Read some records
    read_record(&db, "John");
    read_record(&db, "Jane");
    read_record(&db, "Bob");
    read_record(&db, "Alice");

    // Cleanup
    cleanup(&db);

    return 0;
}