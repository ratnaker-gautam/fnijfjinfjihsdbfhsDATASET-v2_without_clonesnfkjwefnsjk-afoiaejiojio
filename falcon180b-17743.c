//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_FIELD_LENGTH 50

typedef struct {
    char *fields[MAX_FIELD_LENGTH];
    int num_fields;
} Record;

Record records[MAX_RECORDS];
int num_records = 0;

void add_record(char *fields[], int num_fields) {
    Record *record = &records[num_records];
    record->num_fields = num_fields;
    for (int i = 0; i < num_fields; i++) {
        record->fields[i] = strdup(fields[i]);
    }
    num_records++;
}

void print_record(Record *record) {
    for (int i = 0; i < record->num_fields; i++) {
        printf("%s ", record->fields[i]);
    }
    printf("\n");
}

void search_records(char *query_fields[], int num_query_fields) {
    for (int i = 0; i < num_records; i++) {
        Record *record = &records[i];
        int match = 1;
        for (int j = 0; j < num_query_fields; j++) {
            char *query_field = query_fields[j];
            int field_index = -1;
            for (int k = 0; k < record->num_fields; k++) {
                if (strcmp(record->fields[k], query_field) == 0) {
                    field_index = k;
                    break;
                }
            }
            if (field_index == -1) {
                match = 0;
                break;
            }
        }
        if (match) {
            print_record(record);
        }
    }
}

int main() {
    add_record((char *[]){"John", "Doe", "25"}, 3);
    add_record((char *[]){"Jane", "Doe", "30"}, 3);
    add_record((char *[]){"Bob", "Smith", "40"}, 3);
    add_record((char *[]){"Alice", "Johnson", "35"}, 3);

    search_records((char *[]){"Doe", "30"}, 2);

    return 0;
}