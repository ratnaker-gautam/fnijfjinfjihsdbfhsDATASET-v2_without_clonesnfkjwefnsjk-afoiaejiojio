//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LEN 100
#define MAX_VAL_LEN 1000
#define MAX_NUM_RECORDS 1000
#define MAX_NUM_FIELDS 10

typedef struct {
    char key[MAX_KEY_LEN];
    char val[MAX_VAL_LEN];
} Record;

typedef struct {
    char field[MAX_KEY_LEN];
    int index;
} Field;

int numRecords = 0;
int numFields = 0;
Record records[MAX_NUM_RECORDS];
Field fields[MAX_NUM_FIELDS];

void addRecord(char* key, char* val) {
    if (numRecords >= MAX_NUM_RECORDS) {
        printf("Error: Maximum number of records reached.\n");
        return;
    }
    strcpy(records[numRecords].key, key);
    strcpy(records[numRecords].val, val);
    numRecords++;
}

void addField(char* field) {
    if (numFields >= MAX_NUM_FIELDS) {
        printf("Error: Maximum number of fields reached.\n");
        return;
    }
    strcpy(fields[numFields].field, field);
    fields[numFields].index = numRecords - 1;
    numFields++;
}

int search(char* key) {
    int i;
    for (i = 0; i < numRecords; i++) {
        if (strcmp(records[i].key, key) == 0) {
            return i;
        }
    }
    return -1;
}

int searchField(char* field) {
    int i;
    for (i = 0; i < numFields; i++) {
        if (strcmp(fields[i].field, field) == 0) {
            return fields[i].index;
        }
    }
    return -1;
}

void printRecord(int index) {
    if (index >= 0 && index < numRecords) {
        printf("Key: %s\n", records[index].key);
        printf("Value: %s\n", records[index].val);
    } else {
        printf("Error: Invalid record index.\n");
    }
}

void printField(int index) {
    if (index >= 0 && index < numFields) {
        printf("Field: %s\n", fields[index].field);
        printf("Index: %d\n", fields[index].index);
    } else {
        printf("Error: Invalid field index.\n");
    }
}

int main() {
    addField("Name");
    addField("Age");
    addRecord("John", "25");
    addRecord("Jane", "30");
    addRecord("Bob", "20");
    printRecord(0);
    printRecord(1);
    printRecord(2);
    printField(0);
    printField(1);
    return 0;
}