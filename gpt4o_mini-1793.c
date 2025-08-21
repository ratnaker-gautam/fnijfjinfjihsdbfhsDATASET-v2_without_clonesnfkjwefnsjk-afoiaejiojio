//GPT-4o-mini DATASET v1.0 Category: Database simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define NAME_LENGTH 50

typedef struct {
    int id;
    char name[NAME_LENGTH];
    int age;
} Person;

typedef struct {
    Person records[MAX_RECORDS];
    int current_size;
} Database;

void initialize_database(Database *db) {
    db->current_size = 0;
    printf("🎉 Database Initialized! Ready to hold your records! 🎉\n");
}

void add_record(Database *db, int id, const char *name, int age) {
    if (db->current_size >= MAX_RECORDS) {
        printf("😱 Database is full! Can't add more records!\n");
        return;
    }
    db->records[db->current_size].id = id;
    strncpy(db->records[db->current_size].name, name, NAME_LENGTH);
    db->records[db->current_size].age = age;
    db->current_size++;
    printf("✨ Record Added: ID: %d, Name: %s, Age: %d ✨\n", id, name, age);
}

void display_records(const Database *db) {
    if (db->current_size == 0) {
        printf("😮 No records found in the database! 😮\n");
        return;
    }
    printf("📊 Current Records in Database:\n");
    for (int i = 0; i < db->current_size; i++) {
        printf("ID: %d, Name: %s, Age: %d\n", 
            db->records[i].id, db->records[i].name, db->records[i].age);
    }
}

void delete_record(Database *db, int id) {
    int found = 0;
    for (int i = 0; i < db->current_size; i++) {
        if (db->records[i].id == id) {
            found = 1;
            printf("❗ Record Deleted: ID: %d, Name: %s, Age: %d ❗\n", 
                db->records[i].id, db->records[i].name, db->records[i].age);
            for (int j = i; j < db->current_size - 1; j++) {
                db->records[j] = db->records[j + 1];
            }
            db->current_size--;
            break;
        }
    }
    if (!found) {
        printf("🚫 No record found with ID: %d 🚫\n", id);
    }
}

int main() {
    Database db;
    initialize_database(&db);
    
    // Adding some records
    add_record(&db, 1, "Alice", 30);
    add_record(&db, 2, "Bob", 25);
    add_record(&db, 3, "Charlie", 35);
    
    // Displaying all records
    display_records(&db);
    
    // Deleting a record
    delete_record(&db, 2);
    
    // Displaying after deletion
    display_records(&db);

    // Trying to delete a non-existent record
    delete_record(&db, 5);

    // Adding more records
    add_record(&db, 4, "David", 40);
    add_record(&db, 5, "Eva", 28);
    
    // Final display
    display_records(&db);

    // Simulating full database
    for (int i = 6; i <= 106; i++) {
        char name[NAME_LENGTH];
        snprintf(name, NAME_LENGTH, "Person_%d", i);
        add_record(&db, i, name, i * 10);
    }

    // Final records display
    display_records(&db);

    return 0;
}