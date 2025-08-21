//GEMINI-pro DATASET v1.0 Category: Database Indexing System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_FIELD_LENGTH 50

typedef struct record {
    int id;
    char name[MAX_FIELD_LENGTH];
    char address[MAX_FIELD_LENGTH];
    char phone[MAX_FIELD_LENGTH];
} record_t;

typedef struct index {
    int field;
    int offset;
} index_t;

record_t records[MAX_RECORDS];
index_t indexes[MAX_RECORDS];

int num_records = 0;
int num_indexes = 0;

void add_record(int id, char *name, char *address, char *phone) {
    records[num_records].id = id;
    strcpy(records[num_records].name, name);
    strcpy(records[num_records].address, address);
    strcpy(records[num_records].phone, phone);
    num_records++;
}

void add_index(int field, int offset) {
    indexes[num_indexes].field = field;
    indexes[num_indexes].offset = offset;
    num_indexes++;
}

void print_records() {
    for (int i = 0; i < num_records; i++) {
        printf("%d %s %s %s\n", records[i].id, records[i].name, records[i].address, records[i].phone);
    }
}

void print_indexes() {
    for (int i = 0; i < num_indexes; i++) {
        printf("%d %d\n", indexes[i].field, indexes[i].offset);
    }
}

int main() {
    // Add some records
    add_record(1, "John Doe", "123 Main Street", "555-1212");
    add_record(2, "Jane Doe", "456 Elm Street", "555-1213");
    add_record(3, "John Smith", "789 Oak Street", "555-1214");

    // Add some indexes
    add_index(0, 0); // Index on the ID field
    add_index(1, sizeof(int)); // Index on the name field
    add_index(2, sizeof(int) + sizeof(char) * MAX_FIELD_LENGTH); // Index on the address field
    add_index(3, sizeof(int) + sizeof(char) * MAX_FIELD_LENGTH * 2); // Index on the phone field

    // Print the records
    printf("Records:\n");
    print_records();

    // Print the indexes
    printf("\nIndexes:\n");
    print_indexes();

    return 0;
}