//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_SIZE 100

typedef struct {
    char key[MAX_ENTRY_SIZE];
    int value;
} Entry;

Entry entries[MAX_ENTRIES];
int numEntries = 0;

void addEntry(char* key, int value) {
    if (numEntries >= MAX_ENTRIES) {
        printf("Error: database is full\n");
        return;
    }
    strcpy(entries[numEntries].key, key);
    entries[numEntries].value = value;
    numEntries++;
}

void deleteEntry(char* key) {
    int i;
    for (i = 0; i < numEntries; i++) {
        if (strcmp(entries[i].key, key) == 0) {
            memmove(&entries[i], &entries[i+1], sizeof(Entry) * (numEntries - i - 1));
            numEntries--;
            return;
        }
    }
    printf("Error: entry not found\n");
}

void searchEntry(char* key) {
    int i;
    for (i = 0; i < numEntries; i++) {
        if (strcmp(entries[i].key, key) == 0) {
            printf("Value: %d\n", entries[i].value);
            return;
        }
    }
    printf("Error: entry not found\n");
}

void surrealistDatabase() {
    char choice;
    do {
        printf("Surrealist Database\n");
        printf("1. Add entry\n");
        printf("2. Delete entry\n");
        printf("3. Search entry\n");
        printf("4. Exit\n");
        scanf("%c", &choice);
        switch (choice) {
            case '1':
                char key[MAX_ENTRY_SIZE];
                int value;
                printf("Enter key: ");
                scanf("%s", key);
                printf("Enter value: ");
                scanf("%d", &value);
                addEntry(key, value);
                break;
            case '2':
                char delKey[MAX_ENTRY_SIZE];
                printf("Enter key to delete: ");
                scanf("%s", delKey);
                deleteEntry(delKey);
                break;
            case '3':
                char searchKey[MAX_ENTRY_SIZE];
                printf("Enter key to search: ");
                scanf("%s", searchKey);
                searchEntry(searchKey);
                break;
            case '4':
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice\n");
        }
    } while (choice!= '4');
}

int main() {
    surrealistDatabase();
    return 0;
}