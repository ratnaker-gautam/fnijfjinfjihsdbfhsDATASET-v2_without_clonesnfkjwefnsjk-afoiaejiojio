//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_RECORDS 1000
#define MAX_NAME_LENGTH 100
#define NUM_THREADS 5

typedef struct {
    int id;
    char name[MAX_NAME_LENGTH];
} Record;

typedef struct {
    Record records[MAX_RECORDS];
    int count;
    pthread_mutex_t lock;
} Database;

Database db;

void init_database(Database* db) {
    db->count = 0;
    pthread_mutex_init(&db->lock, NULL);
}

void add_record(Database* db, const char* name) {
    pthread_mutex_lock(&db->lock);
    if (db->count < MAX_RECORDS) {
        db->records[db->count].id = db->count + 1;
        strcpy(db->records[db->count].name, name);
        db->count++;
    } else {
        printf("Database is full!\n");
    }
    pthread_mutex_unlock(&db->lock);
}

void* add_records(void* arg) {
    char names[NUM_THREADS][MAX_NAME_LENGTH] = {"Alice", "Bob", "Charlie", "Diana", "Eve"};
    int thread_id = *((int*) arg);
    
    for (int i = thread_id; i < NUM_THREADS; i++) {
        add_record(&db, names[i]);
        printf("Thread %d added record: %s\n", thread_id, names[i]);
        sleep(1); // Simulating some work
    }
    
    return NULL;
}

void print_database(Database* db) {
    pthread_mutex_lock(&db->lock);
    printf("\nCurrent Database Records:\n");
    for (int i = 0; i < db->count; i++) {
        printf("ID: %d, Name: %s\n", db->records[i].id, db->records[i].name);
    }
    pthread_mutex_unlock(&db->lock);
}

int main() {
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    init_database(&db);

    // Create threads to add records
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i;
        if (pthread_create(&threads[i], NULL, add_records, &thread_ids[i]) != 0) {
            perror("Failed to create thread");
            return 1;
        }
    }

    // Wait for all threads to complete
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the final content of the database
    print_database(&db);
    
    // Clean up resources
    pthread_mutex_destroy(&db.lock);
    
    return 0;
}