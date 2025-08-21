//GPT-4o-mini DATASET v1.0 Category: Database simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>

#define MAX_RECORDS 10
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
} Record;

typedef struct {
    Record records[MAX_RECORDS];
    int count;
    pthread_mutex_t lock;
} Database;

Database db;

void init_database() {
    db.count = 0;
    pthread_mutex_init(&db.lock, NULL);
}

void destroy_database() {
    pthread_mutex_destroy(&db.lock);
}

void add_record(const char* name) {
    pthread_mutex_lock(&db.lock);
    
    if (db.count < MAX_RECORDS) {
        strcpy(db.records[db.count].name, name);
        db.count++;
        printf("Added record: %s\n", name);
    } else {
        printf("Database is full! Cannot add record: %s\n", name);
    }

    pthread_mutex_unlock(&db.lock);
}

void display_records() {
    pthread_mutex_lock(&db.lock);
    
    printf("Current Records:\n");
    for (int i = 0; i < db.count; ++i) {
        printf("%d: %s\n", i + 1, db.records[i].name);
    }
    
    pthread_mutex_unlock(&db.lock);
}

void* writer_thread(void* arg) {
    char names[5][MAX_NAME_LENGTH] = {"Alice", "Bob", "Charlie", "David", "Eve"};
    
    for (int i = 0; i < 5; i++) {
        sleep(rand() % 2);
        add_record(names[i]);
    }
    return NULL;
}

void* reader_thread(void* arg) {
    for (int i = 0; i < 5; i++) {
        sleep(rand() % 2);
        display_records();
    }
    return NULL;
}

int main() {
    init_database();
    
    pthread_t writers[3];
    pthread_t readers[3];
    
    for (int i = 0; i < 3; i++) {
        pthread_create(&writers[i], NULL, writer_thread, NULL);
        pthread_create(&readers[i], NULL, reader_thread, NULL);
    }
    
    for (int i = 0; i < 3; i++) {
        pthread_join(writers[i], NULL);
        pthread_join(readers[i], NULL);
    }

    destroy_database();
    
    return 0;
}