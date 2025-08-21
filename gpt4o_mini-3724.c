//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_RECORDS 100
#define NAME_LENGTH 50
#define KEY_LENGTH 20

typedef struct {
    char key[KEY_LENGTH];
    char value[NAME_LENGTH];
} Record;

typedef struct {
    Record records[MAX_RECORDS];
    int count;
} Database;

Database db;
pthread_mutex_t db_mutex;

void init_database() {
    db.count = 0;
}

void add_record(const char* key, const char* value) {
    pthread_mutex_lock(&db_mutex);
    if (db.count < MAX_RECORDS) {
        strncpy(db.records[db.count].key, key, KEY_LENGTH);
        strncpy(db.records[db.count].value, value, NAME_LENGTH);
        db.count++;
    } else {
        printf("Database is full!\n");
    }
    pthread_mutex_unlock(&db_mutex);
}

Record* search_record(const char* key) {
    pthread_mutex_lock(&db_mutex);
    for (int i = 0; i < db.count; i++) {
        if (strcmp(db.records[i].key, key) == 0) {
            pthread_mutex_unlock(&db_mutex);
            return &db.records[i];
        }
    }
    pthread_mutex_unlock(&db_mutex);
    return NULL;
}

void* async_search(void* key) {
    char* search_key = (char*)key;
    Record* result = search_record(search_key);
    if (result != NULL) {
        printf("Record found: Key = %s, Value = %s\n", result->key, result->value);
    } else {
        printf("Record with Key = %s not found.\n", search_key);
    }
    free(search_key);
    return NULL;
}

int main() {
    pthread_mutex_init(&db_mutex, NULL);
    init_database();
    
    // Adding some records to the database
    add_record("123", "Alice");
    add_record("456", "Bob");
    add_record("789", "Charlie");

    // Performing asynchronous searches
    pthread_t threads[5];

    char* keys_to_search[] = {
        strdup("123"),
        strdup("456"),
        strdup("000"), // Not found
        strdup("789"),
        strdup("999")  // Not found
    };

    for (int i = 0; i < 5; i++) {
        pthread_create(&threads[i], NULL, async_search, keys_to_search[i]);
    }

    for (int i = 0; i < 5; i++) {
        pthread_join(threads[i], NULL);
    }
    
    pthread_mutex_destroy(&db_mutex);
    return 0;
}