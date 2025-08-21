//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_SIZE 100
#define MAX_VALUE_SIZE 1000
#define MAX_NUM_KEYS 1000

typedef struct {
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];
} Record;

typedef struct {
    Record records[MAX_NUM_KEYS];
    int numKeys;
} Database;

void initializeDatabase(Database *db) {
    db->numKeys = 0;
}

int addRecord(Database *db, char *key, char *value) {
    if (db->numKeys >= MAX_NUM_KEYS) {
        return -1;
    }

    strcpy(db->records[db->numKeys].key, key);
    strcpy(db->records[db->numKeys].value, value);

    db->numKeys++;

    return db->numKeys - 1;
}

int searchRecord(Database *db, char *key) {
    for (int i = 0; i < db->numKeys; i++) {
        if (strcmp(db->records[i].key, key) == 0) {
            return i;
        }
    }

    return -1;
}

int main() {
    Database db;
    initializeDatabase(&db);

    int choice;
    do {
        printf("1. Add Record\n");
        printf("2. Search Record\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                char key[MAX_KEY_SIZE];
                char value[MAX_VALUE_SIZE];
                printf("Enter key: ");
                scanf("%s", key);
                printf("Enter value: ");
                scanf("%s", value);

                int index = addRecord(&db, key, value);
                if (index!= -1) {
                    printf("Record added with index %d\n", index);
                } else {
                    printf("Failed to add record\n");
                }
                break;

            case 2:
                char searchKey[MAX_KEY_SIZE];
                printf("Enter key to search: ");
                scanf("%s", searchKey);

                int resultIndex = searchRecord(&db, searchKey);
                if (resultIndex!= -1) {
                    printf("Record found with index %d\n", resultIndex);
                    printf("Key: %s\n", db.records[resultIndex].key);
                    printf("Value: %s\n", db.records[resultIndex].value);
                } else {
                    printf("Record not found\n");
                }
                break;

            case 3:
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid choice\n");
        }
    } while(choice!= 3);

    return 0;
}