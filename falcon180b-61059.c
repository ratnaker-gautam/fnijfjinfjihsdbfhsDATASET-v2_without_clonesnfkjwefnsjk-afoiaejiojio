//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_FIELD_SIZE 50
#define MAX_KEY_SIZE 10

typedef struct record {
    char key[MAX_KEY_SIZE];
    char fields[MAX_FIELD_SIZE][MAX_FIELD_SIZE];
    int num_fields;
} Record;

void create_table(Record table[], int num_records) {
    int i;
    for (i = 0; i < num_records; i++) {
        table[i].num_fields = 0;
    }
}

void add_record(Record table[], int num_records, char key[], char field[], int field_size) {
    int i;
    for (i = 0; i < num_records; i++) {
        if (strcmp(table[i].key, key) == 0) {
            strcpy(table[i].fields[table[i].num_fields], field);
            table[i].num_fields++;
            return;
        }
    }
    strcpy(table[num_records - 1].key, key);
    strcpy(table[num_records - 1].fields[0], field);
    table[num_records - 1].num_fields = 1;
}

void print_table(Record table[], int num_records) {
    int i, j;
    for (i = 0; i < num_records; i++) {
        printf("Key: %s\n", table[i].key);
        printf("Number of fields: %d\n", table[i].num_fields);
        for (j = 0; j < table[i].num_fields; j++) {
            printf("Field %d: %s\n", j + 1, table[i].fields[j]);
        }
        printf("\n");
    }
}

int main() {
    Record table[MAX_RECORDS];
    create_table(table, MAX_RECORDS);
    add_record(table, 0, "John", "Doe", strlen("Doe"));
    add_record(table, 0, "Jane", "Doe", strlen("Doe"));
    add_record(table, 0, "Bob", "Smith", strlen("Smith"));
    add_record(table, 0, "Alice", "Johnson", strlen("Johnson"));
    print_table(table, MAX_RECORDS);
    return 0;
}