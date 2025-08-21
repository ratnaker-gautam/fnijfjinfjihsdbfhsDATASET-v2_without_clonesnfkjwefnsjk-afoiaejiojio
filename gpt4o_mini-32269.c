//GPT-4o-mini DATASET v1.0 Category: Database simulation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define NAME_LENGTH 50
#define AGE_LENGTH 3
#define ADDR_LENGTH 100

typedef struct {
    int id;
    char name[NAME_LENGTH];
    int age;
    char address[ADDR_LENGTH];
} Record;

typedef struct {
    Record records[MAX_RECORDS];
    int count;
} Database;

void initializeDatabase(Database *db) {
    db->count = 0;
}

void addRecord(Database *db) {
    if (db->count >= MAX_RECORDS) {
        printf("Database is full. Cannot add more records.\n");
        return;
    }

    Record newRecord;

    printf("Enter ID: ");
    scanf("%d", &newRecord.id);
    printf("Enter Name: ");
    getchar(); // to consume newline
    fgets(newRecord.name, NAME_LENGTH, stdin);
    newRecord.name[strcspn(newRecord.name, "\n")] = 0; // Remove trailing newline
    printf("Enter Age: ");
    scanf("%d", &newRecord.age);
    printf("Enter Address: ");
    getchar(); // to consume newline
    fgets(newRecord.address, ADDR_LENGTH, stdin);
    newRecord.address[strcspn(newRecord.address, "\n")] = 0; // Remove trailing newline

    db->records[db->count] = newRecord;
    db->count++;
    printf("Record added successfully!\n");
}

void viewRecords(Database *db) {
    if (db->count == 0) {
        printf("No records found in the database.\n");
        return;
    }

    printf("\n--- Database Records ---\n");
    for (int i = 0; i < db->count; i++) {
        printf("ID: %d, Name: %s, Age: %d, Address: %s\n", db->records[i].id, db->records[i].name, db->records[i].age, db->records[i].address);
    }
    printf("------------------------\n");
}

void searchRecord(Database *db) {
    int idToSearch;
    printf("Enter ID to search: ");
    scanf("%d", &idToSearch);

    for (int i = 0; i < db->count; i++) {
        if (db->records[i].id == idToSearch) {
            printf("Record found! ID: %d, Name: %s, Age: %d, Address: %s\n",
                   db->records[i].id, db->records[i].name, db->records[i].age, db->records[i].address);
            return;
        }
    }

    printf("No record found with ID: %d\n", idToSearch);
}

void deleteRecord(Database *db) {
    int idToDelete;
    printf("Enter ID of the record to delete: ");
    scanf("%d", &idToDelete);
  
    for (int i = 0; i < db->count; i++) {
        if (db->records[i].id == idToDelete) {
            for (int j = i; j < db->count - 1; j++) {
                db->records[j] = db->records[j + 1];
            }
            db->count--;
            printf("Record deleted successfully!\n");
            return;
        }
    }
    printf("No record found with ID: %d\n", idToDelete);
}

void updateRecord(Database *db) {
    int idToUpdate;
    printf("Enter ID of the record to update: ");
    scanf("%d", &idToUpdate);
  
    for (int i = 0; i < db->count; i++) {
        if (db->records[i].id == idToUpdate) {
            printf("Updating record ID: %d\n", idToUpdate);
            printf("Enter new Name: ");
            getchar();
            fgets(db->records[i].name, NAME_LENGTH, stdin);
            db->records[i].name[strcspn(db->records[i].name, "\n")] = 0; // Remove trailing newline
            printf("Enter new Age: ");
            scanf("%d", &db->records[i].age);
            printf("Enter new Address: ");
            getchar();
            fgets(db->records[i].address, ADDR_LENGTH, stdin);
            db->records[i].address[strcspn(db->records[i].address, "\n")] = 0; // Remove trailing newline
            printf("Record updated successfully!\n");
            return;
        }
    }
    printf("No record found with ID: %d\n", idToUpdate);
}

void menu() {
    printf("\n--- Database Menu ---\n");
    printf("1. Add Record\n");
    printf("2. View Records\n");
    printf("3. Search Record\n");
    printf("4. Update Record\n");
    printf("5. Delete Record\n");
    printf("6. Exit\n");
    printf("----------------------\n");
}

int main() {
    Database db;
    initializeDatabase(&db);

    int choice;

    do {
        menu();
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addRecord(&db);
                break;
            case 2:
                viewRecords(&db);
                break;
            case 3:
                searchRecord(&db);
                break;
            case 4:
                updateRecord(&db);
                break;
            case 5:
                deleteRecord(&db);
                break;
            case 6:
                printf("Exiting program. Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 6);

    return 0;
}