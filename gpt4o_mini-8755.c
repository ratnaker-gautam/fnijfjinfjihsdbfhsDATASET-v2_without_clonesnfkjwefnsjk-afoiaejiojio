//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_LENGTH 256

typedef struct {
    int id;
    char name[MAX_LENGTH];
    float score;
} Record;

typedef struct {
    Record records[MAX_RECORDS];
    int count;
} Database;

typedef struct {
    int id;
    int position;
} Index;

typedef struct {
    Index indices[MAX_RECORDS];
    int count;
} IndexTable;

Database db;
IndexTable indexTable;

void initialize_db() {
    db.count = 0;
    indexTable.count = 0;
}

void add_record(int id, const char *name, float score) {
    if (db.count >= MAX_RECORDS) {
        printf("Database is full!\n");
        return;
    }
    Record newRecord = {id, "", score};
    strncpy(newRecord.name, name, MAX_LENGTH - 1);
    newRecord.name[MAX_LENGTH - 1] = '\0';
    db.records[db.count] = newRecord;

    Index newIndex = {id, db.count};
    indexTable.indices[indexTable.count++] = newIndex;

    db.count++;
}

void display_records() {
    printf("\nRecords in Database:\n");
    for (int i = 0; i < db.count; i++) {
        printf("ID: %d, Name: %s, Score: %.2f\n", db.records[i].id, db.records[i].name, db.records[i].score);
    }
}

void display_index() {
    printf("\nIndex Table:\n");
    for (int i = 0; i < indexTable.count; i++) {
        printf("ID: %d, Position: %d\n", indexTable.indices[i].id, indexTable.indices[i].position);
    }
}

int find_record(int id) {
    for (int i = 0; i < indexTable.count; i++) {
        if (indexTable.indices[i].id == id) {
            return indexTable.indices[i].position;
        }
    }
    return -1;
}

void update_record(int id, const char *new_name, float new_score) {
    int position = find_record(id);
    if (position == -1) {
        printf("Record with ID %d not found!\n", id);
        return;
    }
    Record *recordToUpdate = &db.records[position];
    strncpy(recordToUpdate->name, new_name, MAX_LENGTH - 1);
    recordToUpdate->name[MAX_LENGTH - 1] = '\0';
    recordToUpdate->score = new_score;
}

void delete_record(int id) {
    int position = find_record(id);
    if (position == -1) {
        printf("Record with ID %d not found!\n", id);
        return;
    }
    
    // Shift records after deleted position
    for (int i = position; i < db.count - 1; i++) {
        db.records[i] = db.records[i + 1];
    }
    
    // Shift indices
    for (int i = 0; i < indexTable.count; i++) {
        if (indexTable.indices[i].position == position) {
            for (int j = i; j < indexTable.count - 1; j++) {
                indexTable.indices[j] = indexTable.indices[j + 1];
            }
            indexTable.count--;
            break;
        } else if (indexTable.indices[i].position > position) {
            indexTable.indices[i].position--;
        }
    }
    db.count--;
}

int main() {
    initialize_db();

    add_record(1, "Alice", 89.5);
    add_record(2, "Bob", 75.2);
    add_record(3, "Charlie", 88.8);
    
    display_records();
    display_index();

    update_record(2, "Bobby", 83.0);
    printf("\nAfter updating Bob's record:\n");
    display_records();

    delete_record(1);
    printf("\nAfter deleting Alice's record:\n");
    display_records();
    display_index();

    return 0;
}