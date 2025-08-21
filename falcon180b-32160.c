//Falcon-180B DATASET v1.0 Category: Database querying ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_FIELD_SIZE 50

struct record {
    char *fields[MAX_FIELD_SIZE];
    int num_fields;
};

void read_csv_file(char *filename, struct record *records, int *num_records) {
    FILE *fp;
    char line[MAX_FIELD_SIZE];
    char delimiter = ',';
    char *token;
    int field_count = 0;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error opening file: %s\n", filename);
        exit(1);
    }

    *num_records = 0;
    while (fgets(line, MAX_FIELD_SIZE, fp)!= NULL) {
        field_count = 0;
        token = strtok(line, &delimiter);
        while (token!= NULL) {
            records[*num_records].fields[field_count] = strdup(token);
            field_count++;
            token = strtok(NULL, &delimiter);
        }
        records[*num_records].num_fields = field_count;
        (*num_records)++;
    }

    fclose(fp);
}

void print_record(struct record *record) {
    int i;

    for (i = 0; i < record->num_fields; i++) {
        printf("%s ", record->fields[i]);
    }
    printf("\n");
}

int main() {
    struct record records[MAX_RECORDS];
    int num_records = 0;

    read_csv_file("data.csv", records, &num_records);

    printf("Total number of records: %d\n", num_records);

    printf("All records:\n");
    for (int i = 0; i < num_records; i++) {
        print_record(&records[i]);
    }

    printf("Records with more than two fields:\n");
    for (int i = 0; i < num_records; i++) {
        if (records[i].num_fields > 2) {
            print_record(&records[i]);
        }
    }

    printf("Records with 'John' in the first field:\n");
    for (int i = 0; i < num_records; i++) {
        if (strcmp(records[i].fields[0], "John") == 0) {
            print_record(&records[i]);
        }
    }

    return 0;
}