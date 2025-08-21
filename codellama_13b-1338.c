//Code Llama-13B DATASET v1.0 Category: Database simulation ; Style: light-weight
// database.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100

typedef struct {
    int id;
    char name[20];
    char address[50];
} Record;

Record records[MAX_RECORDS];

int num_records = 0;

void add_record(Record record) {
    if (num_records >= MAX_RECORDS) {
        printf("Database is full.\n");
        return;
    }

    records[num_records] = record;
    num_records++;
}

Record* find_record(int id) {
    for (int i = 0; i < num_records; i++) {
        if (records[i].id == id) {
            return &records[i];
        }
    }

    return NULL;
}

void update_record(int id, char* name, char* address) {
    Record* record = find_record(id);
    if (record == NULL) {
        printf("Record not found.\n");
        return;
    }

    strcpy(record->name, name);
    strcpy(record->address, address);
}

void delete_record(int id) {
    Record* record = find_record(id);
    if (record == NULL) {
        printf("Record not found.\n");
        return;
    }

    for (int i = 0; i < num_records; i++) {
        if (records[i].id == id) {
            records[i] = records[num_records - 1];
            num_records--;
            break;
        }
    }
}

void print_records() {
    for (int i = 0; i < num_records; i++) {
        printf("%d\t%s\t%s\n", records[i].id, records[i].name, records[i].address);
    }
}

int main() {
    // Add a few records
    add_record((Record){1, "John", "123 Main St"});
    add_record((Record){2, "Jane", "456 Elm St"});
    add_record((Record){3, "Bob", "789 Oak St"});

    // Update a record
    update_record(2, "Jane Doe", "901 Maple St");

    // Delete a record
    delete_record(1);

    // Print all records
    print_records();

    return 0;
}