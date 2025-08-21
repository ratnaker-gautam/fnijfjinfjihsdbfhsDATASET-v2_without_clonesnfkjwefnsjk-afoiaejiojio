//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: funny
// This is a program to create a database indexing system in C
// It's funny because who uses C for databases?

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEYS 1000
#define MAX_KEY_LEN 50
#define MAX_VALUES 1000
#define MAX_VALUE_LEN 100

typedef struct {
    char key[MAX_KEY_LEN];
    char value[MAX_VALUE_LEN];
} Record;

Record database[MAX_KEYS];
int num_records;

void initDatabase() {
    num_records = 0;
    for (int i = 0; i < MAX_KEYS; i++) {
        database[i].key[0] = '\0';
        database[i].value[0] = '\0';
    }
}

int addRecord(char* key, char* value) {
    if (num_records >= MAX_KEYS) {
        printf("Database is full!\n");
        return -1;
    }

    strcpy(database[num_records].key, key);
    strcpy(database[num_records].value, value);
    num_records++;

    return 0;
}

int searchRecord(char* key) {
    for (int i = 0; i < num_records; i++) {
        if (strcmp(database[i].key, key) == 0) {
            printf("Record found:\nKey: %s\nValue: %s\n", database[i].key, database[i].value);
            return 0;
        }
    }

    printf("Record not found.\n");
    return -1;
}

int main() {
    initDatabase();

    while (1) {
        printf("1. Add record\n2. Search record\n3. Exit\n");
        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1: {
                char key[MAX_KEY_LEN];
                char value[MAX_VALUE_LEN];
                printf("Enter key: ");
                scanf("%s", key);
                printf("Enter value: ");
                scanf("%s", value);

                addRecord(key, value);
                break;
            }

            case 2: {
                char key[MAX_KEY_LEN];
                printf("Enter key: ");
                scanf("%s", key);

                int result = searchRecord(key);
                if (result == 0) {
                    break;
                } else {
                    continue;
                }
            }

            case 3: {
                exit(0);
            }

            default: {
                printf("Invalid choice.\n");
            }
        }
    }

    return 0;
}