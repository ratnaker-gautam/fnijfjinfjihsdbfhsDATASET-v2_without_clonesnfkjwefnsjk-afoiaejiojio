//GPT-4o-mini DATASET v1.0 Category: Database simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define NAME_LENGTH 50
#define AGE_LENGTH 3
#define ADDRESS_LENGTH 100

typedef struct {
    int id;
    char name[NAME_LENGTH];
    int age;
    char address[ADDRESS_LENGTH];
} Record;

typedef struct {
    Record records[MAX_RECORDS];
    int count;
} Database;

// Function prototypes
void initializeDatabase(Database *db);
void addRecord(Database *db);
void displayRecords(Database *db);
void searchRecord(Database *db);
void deleteRecord(Database *db);
void saveToFile(Database *db, const char *filename);
void loadFromFile(Database *db, const char *filename);

int main() {
    Database db;
    initializeDatabase(&db);
    loadFromFile(&db, "records.txt");

    int choice;
    do {
        printf("\n--- Database Menu ---\n");
        printf("1. Add Record\n");
        printf("2. Display Records\n");
        printf("3. Search Record\n");
        printf("4. Delete Record\n");
        printf("5. Save to File\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Consume newline

        switch (choice) {
            case 1:
                addRecord(&db);
                break;
            case 2:
                displayRecords(&db);
                break;
            case 3:
                searchRecord(&db);
                break;
            case 4:
                deleteRecord(&db);
                break;
            case 5:
                saveToFile(&db, "records.txt");
                break;
            case 6:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
                break;
        }
    } while (choice != 6);

    return 0;
}

void initializeDatabase(Database *db) {
    db->count = 0;
}

void addRecord(Database *db) {
    if (db->count >= MAX_RECORDS) {
        printf("Database is full! Cannot add more records.\n");
        return;
    }
    Record *record = &db->records[db->count];
    record->id = db->count + 1;

    printf("Enter name: ");
    fgets(record->name, NAME_LENGTH, stdin);
    strtok(record->name, "\n"); // Remove newline character

    printf("Enter age: ");
    scanf("%d", &record->age);
    getchar(); // Consume newline

    printf("Enter address: ");
    fgets(record->address, ADDRESS_LENGTH, stdin);
    strtok(record->address, "\n"); // Remove newline character

    db->count++;
    printf("Record added successfully!\n");
}

void displayRecords(Database *db) {
    if (db->count == 0) {
        printf("No records found.\n");
        return;
    }
    printf("\n--- Records ---\n");
    for (int i = 0; i < db->count; i++) {
        Record *record = &db->records[i];
        printf("ID: %d, Name: %s, Age: %d, Address: %s\n", record->id, record->name, record->age, record->address);
    }
}

void searchRecord(Database *db) {
    char name[NAME_LENGTH];
    printf("Enter name to search: ");
    fgets(name, NAME_LENGTH, stdin);
    strtok(name, "\n"); // Remove newline character

    int found = 0;
    for (int i = 0; i < db->count; i++) {
        if (strcmp(db->records[i].name, name) == 0) {
            Record *record = &db->records[i];
            printf("Record found: ID: %d, Name: %s, Age: %d, Address: %s\n", record->id, record->name, record->age, record->address);
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("No record found with the name %s.\n", name);
    }
}

void deleteRecord(Database *db) {
    int id;
    printf("Enter ID of record to delete: ");
    scanf("%d", &id);
    getchar(); // Consume newline

    if (id <= 0 || id > db->count) {
        printf("Invalid ID!\n");
        return;
    }

    for (int i = id - 1; i < db->count - 1; i++) {
        db->records[i] = db->records[i + 1];
    }
    db->count--;
    printf("Record deleted successfully!\n");
}

void saveToFile(Database *db, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        printf("Could not open file for writing.\n");
        return;
    }
    for (int i = 0; i < db->count; i++) {
        Record *record = &db->records[i];
        fprintf(file, "%d,%s,%d,%s\n", record->id, record->name, record->age, record->address);
    }
    fclose(file);
    printf("Records saved to %s successfully!\n", filename);
}

void loadFromFile(Database *db, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("No existing records found.\n");
        return;
    }
    
    while (!feof(file) && db->count < MAX_RECORDS) {
        Record *record = &db->records[db->count];
        fscanf(file, "%d,%49[^,],%d,%99[^\n]", &record->id, record->name, &record->age, record->address);
        db->count++;
    }
    
    fclose(file);
    printf("Records loaded successfully!\n");
}