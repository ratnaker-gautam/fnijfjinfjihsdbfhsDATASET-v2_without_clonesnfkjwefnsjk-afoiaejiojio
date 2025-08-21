//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

typedef struct {
    char *key;
    int value;
} Record;

Record database[MAX_SIZE];
int numRecords = 0;

void insertRecord(char *key, int value) {
    if (numRecords >= MAX_SIZE) {
        printf("Error: Database is full.\n");
        return;
    }

    database[numRecords].key = strdup(key);
    database[numRecords].value = value;
    numRecords++;
}

int searchRecord(char *key) {
    int i;

    for (i = 0; i < numRecords; i++) {
        if (strcmp(database[i].key, key) == 0) {
            return database[i].value;
        }
    }

    return -1;
}

int main() {
    int choice;

    do {
        printf("\nRetro Style Database System\n");
        printf("1. Insert Record\n");
        printf("2. Search Record\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            char key[50];
            int value;

            printf("Enter the key: ");
            scanf("%s", key);

            printf("Enter the value: ");
            scanf("%d", &value);

            insertRecord(key, value);
            break;

        case 2:
            char searchKey[50];

            printf("Enter the key to search: ");
            scanf("%s", searchKey);

            int result = searchRecord(searchKey);

            if (result == -1) {
                printf("Record not found.\n");
            } else {
                printf("Record found. Value: %d\n", result);
            }
            break;

        case 3:
            printf("Exiting...\n");
            break;

        default:
            printf("Invalid choice. Please try again.\n");
        }

    } while (choice!= 3);

    return 0;
}