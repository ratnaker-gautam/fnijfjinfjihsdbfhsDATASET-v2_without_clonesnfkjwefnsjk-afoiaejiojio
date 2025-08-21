//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_NAME_LENGTH 50
#define MAX_VALUE_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Record;

void createTable(Record* table) {
    int i;
    for(i=0; i<MAX_RECORDS; i++) {
        strcpy(table[i].name, "");
        strcpy(table[i].value, "");
    }
}

int addRecord(Record* table, char* name, char* value) {
    int i;
    for(i=0; i<MAX_RECORDS; i++) {
        if(strcmp(table[i].name, "") == 0) {
            strcpy(table[i].name, name);
            strcpy(table[i].value, value);
            return 1;
        }
    }
    return 0;
}

int searchRecord(Record* table, char* name) {
    int i;
    for(i=0; i<MAX_RECORDS; i++) {
        if(strcmp(table[i].name, name) == 0) {
            printf("Name: %s, Value: %s\n", table[i].name, table[i].value);
            return 1;
        }
    }
    return 0;
}

void deleteRecord(Record* table, char* name) {
    int i;
    for(i=0; i<MAX_RECORDS; i++) {
        if(strcmp(table[i].name, name) == 0) {
            strcpy(table[i].name, "");
            strcpy(table[i].value, "");
        }
    }
}

int main() {
    Record table[MAX_RECORDS];
    createTable(table);

    char name[MAX_NAME_LENGTH];
    char value[MAX_VALUE_LENGTH];

    while(1) {
        printf("Enter name: ");
        scanf("%s", name);
        printf("Enter value: ");
        scanf("%s", value);

        addRecord(table, name, value);
        printf("\n");
    }

    return 0;
}