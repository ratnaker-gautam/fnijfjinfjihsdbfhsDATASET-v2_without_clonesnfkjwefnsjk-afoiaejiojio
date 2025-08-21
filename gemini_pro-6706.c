//GEMINI-pro DATASET v1.0 Category: Database Indexing System ; Style: funny
#include <stdio.h>
#include <stdlib.h>

#define MAX_RECORDS 1000
#define MAX_FIELDS 10

typedef struct record {
    int id;
    char fields[MAX_FIELDS][256];
} record;

typedef struct index {
    int field;
    int value;
    int record_id;
} index;

record records[MAX_RECORDS];
index indexes[MAX_RECORDS * MAX_FIELDS];
int num_records = 0;
int num_indexes = 0;

void add_record(int id, char **fields) {
    records[num_records].id = id;
    for (int i = 0; i < MAX_FIELDS; i++) {
        strcpy(records[num_records].fields[i], fields[i]);
    }
    num_records++;
}

void add_index(int field, int value, int record_id) {
    indexes[num_indexes].field = field;
    indexes[num_indexes].value = value;
    indexes[num_indexes].record_id = record_id;
    num_indexes++;
}

void search_index(int field, int value) {
    for (int i = 0; i < num_indexes; i++) {
        if (indexes[i].field == field && indexes[i].value == value) {
            printf("Found record %d\n", indexes[i].record_id);
        }
    }
}

int main() {
    // Add some records
    add_record(1, (char *[]) {"John", "Doe", "123 Main Street", "Anytown", "CA", "91234", "555-1212", "john.doe@example.com"});
    add_record(2, (char *[]) {"Jane", "Doe", "456 Elm Street", "Anytown", "CA", "91234", "555-1213", "jane.doe@example.com"});
    add_record(3, (char *[]) {"John", "Smith", "789 Oak Street", "Anytown", "CA", "91234", "555-1214", "john.smith@example.com"});

    // Add some indexes
    add_index(0, 1, 0);
    add_index(0, 2, 1);
    add_index(0, 3, 2);
    add_index(1, 1, 0);
    add_index(1, 2, 1);
    add_index(2, 123, 0);
    add_index(2, 456, 1);
    add_index(2, 789, 2);

    // Search for a record
    search_index(0, 1);

    return 0;
}