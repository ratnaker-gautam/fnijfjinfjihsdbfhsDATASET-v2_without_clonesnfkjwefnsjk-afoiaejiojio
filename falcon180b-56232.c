//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_FIELD_SIZE 50

struct Record {
    char *fields[MAX_FIELD_SIZE];
    int num_fields;
};

struct Table {
    int num_records;
    struct Record records[MAX_RECORDS];
};

void create_table(struct Table *table) {
    table->num_records = 0;
}

void add_record(struct Table *table, char **fields, int num_fields) {
    if (table->num_records >= MAX_RECORDS) {
        printf("Table is full.\n");
        return;
    }

    struct Record *record = &table->records[table->num_records];
    record->num_fields = num_fields;

    for (int i = 0; i < num_fields; i++) {
        record->fields[i] = strdup(fields[i]);
    }

    table->num_records++;
}

void print_table(struct Table *table) {
    for (int i = 0; i < table->num_records; i++) {
        struct Record *record = &table->records[i];

        printf("Record %d:\n", i + 1);
        for (int j = 0; j < record->num_fields; j++) {
            printf("  %s\n", record->fields[j]);
        }
    }
}

int main() {
    struct Table table;
    create_table(&table);

    char *fields1[] = {"John", "Doe", "25"};
    add_record(&table, fields1, 3);

    char *fields2[] = {"Jane", "Doe", "30"};
    add_record(&table, fields2, 3);

    char *fields3[] = {"Bob", "Smith", "45"};
    add_record(&table, fields3, 3);

    print_table(&table);

    return 0;
}