//GEMINI-pro DATASET v1.0 Category: Database Indexing System ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 1000
#define MAX_FIELD_LENGTH 50

typedef struct {
    char name[MAX_FIELD_LENGTH];
    char address[MAX_FIELD_LENGTH];
    char phone[MAX_FIELD_LENGTH];
} record_t;

typedef struct {
    int field;
    int index;
} index_t;

typedef struct {
    record_t records[MAX_RECORDS];
    index_t indexes[MAX_RECORDS];
    int num_records;
    int num_indexes;
} database_t;

database_t database;

void add_record(char *name, char *address, char *phone) {
    strcpy(database.records[database.num_records].name, name);
    strcpy(database.records[database.num_records].address, address);
    strcpy(database.records[database.num_records].phone, phone);
    database.num_records++;
}

void add_index(int field, int index) {
    database.indexes[database.num_indexes].field = field;
    database.indexes[database.num_indexes].index = index;
    database.num_indexes++;
}

void find_record(int field, char *value) {
    int i;
    char *p;
    switch (field) {
        case 0: {
            for (i = 0; i < database.num_records; i++) {
                p = strstr(database.records[i].name, value);
                if (p != NULL) {
                    printf("%s\n", database.records[i].name);
                }
            }
        }
        case 1: {
            for (i = 0; i < database.num_records; i++) {
                p = strstr(database.records[i].address, value);
                if (p != NULL) {
                    printf("%s\n", database.records[i].name);
                }
            }
        }
        case 2: {
            for (i = 0; i < database.num_records; i++) {
                p = strstr(database.records[i].phone, value);
                if (p != NULL) {
                    printf("%s\n", database.records[i].name);
                }
            }
        }
    }
}

int main() {
    add_record("John Doe", "123 Main Street", "555-1212");
    add_record("Jane Doe", "456 Elm Street", "555-1213");
    add_record("Jack Doe", "789 Oak Street", "555-1214");
    add_index(0, 0);
    add_index(1, 1);
    add_index(2, 2);
    find_record(0, "John");
    return 0;
}