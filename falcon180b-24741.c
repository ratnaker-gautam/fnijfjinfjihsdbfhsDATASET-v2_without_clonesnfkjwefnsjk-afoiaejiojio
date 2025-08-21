//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 100
#define MAX_VALUE_LENGTH 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Record;

void createIndex(Record records[], int numRecords, char indexName[]) {
    FILE *indexFile;
    indexFile = fopen(indexName, "w");

    if (indexFile == NULL) {
        printf("Error: Unable to create index file.\n");
        exit(1);
    }

    for (int i = 0; i < numRecords; i++) {
        fprintf(indexFile, "%s\t%s\n", records[i].key, records[i].value);
    }

    fclose(indexFile);
}

void searchIndex(Record records[], int numRecords, char indexName[], char searchKey[]) {
    FILE *indexFile;
    char line[MAX_VALUE_LENGTH];
    int found = 0;

    indexFile = fopen(indexName, "r");

    if (indexFile == NULL) {
        printf("Error: Unable to open index file.\n");
        exit(1);
    }

    while (fgets(line, MAX_VALUE_LENGTH, indexFile)!= NULL) {
        if (strcmp(line, searchKey) == 0) {
            found = 1;
            break;
        }
    }

    fclose(indexFile);

    if (found == 0) {
        printf("Record not found.\n");
    } else {
        printf("Record found.\n");
    }
}

int main() {
    Record records[10];
    int numRecords = 0;

    strcpy(records[numRecords].key, "John");
    strcpy(records[numRecords].value, "123 Main St.");
    numRecords++;

    strcpy(records[numRecords].key, "Jane");
    strcpy(records[numRecords].value, "456 Oak St.");
    numRecords++;

    strcpy(records[numRecords].key, "Bob");
    strcpy(records[numRecords].value, "789 Maple St.");
    numRecords++;

    createIndex(records, numRecords, "index.txt");

    char searchKey[MAX_KEY_LENGTH];
    printf("Enter search key: ");
    scanf("%s", searchKey);

    searchIndex(records, numRecords, "index.txt", searchKey);

    return 0;
}