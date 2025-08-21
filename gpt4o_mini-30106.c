//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include <fcntl.h>

#define MAX_RECORDS 100
#define RECORD_SIZE 64
#define INDEX_SIZE 10
#define DB_NODES 3

typedef struct {
    char data[RECORD_SIZE];
} Record;

typedef struct {
    Record records[MAX_RECORDS];
    int record_count;
    pthread_mutex_t lock;
} Database;

// Database nodes
Database db_nodes[DB_NODES];

// Initialize the database node
void init_database(Database *db) {
    db->record_count = 0;
    pthread_mutex_init(&(db->lock), NULL);
}

// Add a record to the database
int add_record(Database *db, const char *data) {
    pthread_mutex_lock(&(db->lock));
    if (db->record_count >= MAX_RECORDS) {
        pthread_mutex_unlock(&(db->lock));
        return -1; // Database full
    }
    strcpy(db->records[db->record_count].data, data);
    db->record_count++;
    pthread_mutex_unlock(&(db->lock));
    return 0; // Success
}

// Search for a record in the database
int search_record(Database *db, const char *data) {
    pthread_mutex_lock(&(db->lock));
    for (int i = 0; i < db->record_count; i++) {
        if (strcmp(db->records[i].data, data) == 0) {
            pthread_mutex_unlock(&(db->lock));
            return i; // Record found
        }
    }
    pthread_mutex_unlock(&(db->lock));
    return -1; // Record not found
}

// Print all records in the database
void print_records(Database *db) {
    pthread_mutex_lock(&(db->lock));
    for (int i = 0; i < db->record_count; i++) {
        printf("Record [%d]: %s\n", i, db->records[i].data);
    }
    pthread_mutex_unlock(&(db->lock));
}

// Thread function to handle database operation
void *db_operation(void *arg) {
    Database *db = (Database *)arg;
    const char *sample_data[] = {
        "Data1",
        "Data2",
        "Data3",
        "Data4",
        "Data5"
    };
    
    // Add records
    for (int i = 0; i < 5; i++) {
        if (add_record(db, sample_data[i]) == 0) {
            printf("Added: %s\n", sample_data[i]);
        } else {
            printf("Failed to add: %s. Database full.\n", sample_data[i]);
        }
    }
    
    // Try searching for a record
    for (int i = 0; i < 5; i++) {
        int result = search_record(db, sample_data[i]);
        if (result != -1) {
            printf("Found record: %s at index %d\n", sample_data[i], result);
        } else {
            printf("Record not found: %s\n", sample_data[i]);
        }
    }
    
    print_records(db);
    return NULL;
}

int main() {
    pthread_t threads[DB_NODES];

    // Initialize databases
    for (int i = 0; i < DB_NODES; i++) {
        init_database(&db_nodes[i]);
    }

    // Create and run threads for each database node
    for (int i = 0; i < DB_NODES; i++) {
        pthread_create(&threads[i], NULL, db_operation, (void *)&db_nodes[i]);
    }

    // Wait for all threads to complete
    for (int i = 0; i < DB_NODES; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All database operations completed!\n");
    return 0;
}