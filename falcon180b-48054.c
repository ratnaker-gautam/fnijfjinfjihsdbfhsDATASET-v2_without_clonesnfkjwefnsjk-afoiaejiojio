//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 1000
#define MAX_FIELDS 10
#define MAX_FIELD_LENGTH 50

typedef struct record {
    int id;
    char *fields[MAX_FIELDS];
} Record;

typedef struct index {
    char *name;
    Record *records;
    int num_records;
} Index;

void create_index(Index *index, char *name) {
    index->name = strdup(name);
    index->records = (Record *)malloc(MAX_RECORDS * sizeof(Record));
    index->num_records = 0;
}

void add_record(Index *index, int id, char *field1, char *field2, char *field3) {
    Record *record = (Record *)malloc(sizeof(Record));
    record->id = id;
    strncpy(record->fields[0], field1, MAX_FIELD_LENGTH);
    strncpy(record->fields[1], field2, MAX_FIELD_LENGTH);
    strncpy(record->fields[2], field3, MAX_FIELD_LENGTH);
    record->fields[3] = NULL;
    index->records[index->num_records++] = *record;
    free(record);
}

void search_index(Index *index, char *query) {
    int i = 0;
    while (i < index->num_records) {
        Record *record = &index->records[i];
        int field_index = 0;
        while (record->fields[field_index]!= NULL) {
            if (strstr(record->fields[field_index], query)!= NULL) {
                printf("Record found: %d\n", record->id);
                for (int j = 0; j < MAX_FIELDS; j++) {
                    if (record->fields[j]!= NULL) {
                        printf("Field %d: %s\n", j, record->fields[j]);
                    }
                }
                break;
            }
            field_index++;
        }
        i++;
    }
}

int main() {
    Index index;
    create_index(&index, "database");
    add_record(&index, 1, "John", "Doe", "123 Main St");
    add_record(&index, 2, "Jane", "Doe", "456 Maple St");
    add_record(&index, 3, "Bob", "Smith", "789 Oak St");
    search_index(&index, "Doe");
    search_index(&index, "Smith");
    search_index(&index, "St");
    return 0;
}