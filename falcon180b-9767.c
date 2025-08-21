//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_FIELD_SIZE 50

typedef struct {
    char *fields[MAX_FIELD_SIZE];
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

void print_records() {
    printf("Records:\n");
    for (int i = 0; i < num_records; i++) {
        Record *record = &records[i];
        printf("Record %d:\n", i);
        for (int j = 0; j < record->num_fields; j++) {
            printf("Field %d: %s\n", j, record->fields[j]);
        }
    }
}

void delete_record(int record_num) {
    if (record_num >= 0 && record_num < num_records) {
        for (int i = record_num; i < num_records - 1; i++) {
            Record *record = &records[i];
            for (int j = 0; j < record->num_fields; j++) {
                free(record->fields[j]);
            }
            free(record->fields);
        }
        num_records--;
    } else {
        printf("Invalid record number.\n");
    }
}

int main() {
    add_record((char *[]) {"John", "Doe", "25"}, 3);
    add_record((char *[]) {"Jane", "Doe", "30"}, 3);
    print_records();
    delete_record(1);
    print_records();
    return 0;
}