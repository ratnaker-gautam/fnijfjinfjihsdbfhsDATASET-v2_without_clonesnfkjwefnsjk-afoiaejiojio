//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_NAME_LEN 50
#define MAX_VALUE_LEN 100

typedef struct {
    char name[MAX_NAME_LEN];
    char value[MAX_VALUE_LEN];
} record_t;

int main() {
    record_t database[MAX_RECORDS];
    int num_records = 0;

    // Create a new record
    char name[] = "John Doe";
    char value[] = "123 Main St.";
    strcpy(database[num_records].name, name);
    strcpy(database[num_records].value, value);
    num_records++;

    // Print all records
    printf("All records:\n");
    for (int i = 0; i < num_records; i++) {
        printf("Name: %s\nValue: %s\n", database[i].name, database[i].value);
    }

    // Search for a specific record
    char search_name[] = "John Doe";
    int search_result = search_record(database, num_records, search_name);

    if (search_result == -1) {
        printf("Record not found.\n");
    } else {
        printf("Record found at index %d.\n", search_result);
    }

    return 0;
}

int search_record(record_t database[], int num_records, char* search_name) {
    for (int i = 0; i < num_records; i++) {
        if (strcmp(database[i].name, search_name) == 0) {
            return i;
        }
    }

    return -1;
}