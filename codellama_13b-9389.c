//Code Llama-13B DATASET v1.0 Category: Database simulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_RECORDS 100

typedef struct {
    int id;
    char name[50];
    char email[50];
    char phone[20];
} Record;

void print_record(Record record) {
    printf("%d %s %s %s\n", record.id, record.name, record.email, record.phone);
}

void add_record(Record* records, int* num_records, Record new_record) {
    if (*num_records >= MAX_RECORDS) {
        printf("Database is full, cannot add more records\n");
        return;
    }

    records[*num_records] = new_record;
    *num_records += 1;
}

void remove_record(Record* records, int* num_records, int id) {
    if (*num_records == 0) {
        printf("Database is empty, cannot remove any records\n");
        return;
    }

    for (int i = 0; i < *num_records; i++) {
        if (records[i].id == id) {
            for (int j = i; j < *num_records - 1; j++) {
                records[j] = records[j + 1];
            }
            *num_records -= 1;
            return;
        }
    }

    printf("Record with ID %d not found\n", id);
}

void update_record(Record* records, int* num_records, int id, char* name, char* email, char* phone) {
    if (*num_records == 0) {
        printf("Database is empty, cannot update any records\n");
        return;
    }

    for (int i = 0; i < *num_records; i++) {
        if (records[i].id == id) {
            strcpy(records[i].name, name);
            strcpy(records[i].email, email);
            strcpy(records[i].phone, phone);
            return;
        }
    }

    printf("Record with ID %d not found\n", id);
}

int main() {
    Record records[MAX_RECORDS];
    int num_records = 0;

    // Add some records to the database
    add_record(records, &num_records, (Record){1, "John Doe", "john.doe@example.com", "123-456-7890"});
    add_record(records, &num_records, (Record){2, "Jane Doe", "jane.doe@example.com", "123-456-7891"});
    add_record(records, &num_records, (Record){3, "John Smith", "john.smith@example.com", "123-456-7892"});

    // Remove a record from the database
    remove_record(records, &num_records, 2);

    // Update a record in the database
    update_record(records, &num_records, 1, "Jane Doe", "jane.doe@example.com", "123-456-7891");

    // Print all records in the database
    for (int i = 0; i < num_records; i++) {
        print_record(records[i]);
    }

    return 0;
}