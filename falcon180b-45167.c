//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 10
#define MAX_FIELD_SIZE 50

typedef struct {
    char *fields[MAX_FIELD_SIZE];
    int num_fields;
} Record;

void read_csv_file(const char *filename, Record *records, int *num_records) {
    FILE *fp = fopen(filename, "r");
    char line[MAX_FIELD_SIZE];
    int field_count = 0;

    if (fp == NULL) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        exit(1);
    }

    *num_records = 0;

    while (fgets(line, MAX_FIELD_SIZE, fp)!= NULL) {
        char *token = strtok(line, ",");
        int i = 0;

        while (token!= NULL && i < MAX_FIELD_SIZE) {
            records[*num_records].fields[i] = token;
            i++;
            token = strtok(NULL, ",");
        }

        records[*num_records].num_fields = i;
        (*num_records)++;
    }

    fclose(fp);
}

void print_records(Record *records, int num_records) {
    for (int i = 0; i < num_records; i++) {
        for (int j = 0; j < records[i].num_fields; j++) {
            printf("%s ", records[i].fields[j]);
        }
        printf("\n");
    }
}

void query_records(Record *records, int num_records, char *query) {
    int matches = 0;

    for (int i = 0; i < num_records; i++) {
        int field_index = 0;
        while (records[i].fields[field_index]!= NULL) {
            if (strstr(records[i].fields[field_index], query)!= NULL) {
                printf("%s\n", records[i].fields[0]);
                matches++;
            }
            field_index++;
        }
    }

    if (matches == 0) {
        printf("No records found.\n");
    }
}

int main() {
    Record records[MAX_RECORDS];
    int num_records = 0;

    read_csv_file("data.csv", records, &num_records);
    print_records(records, num_records);

    char query[MAX_FIELD_SIZE];
    printf("Enter query: ");
    scanf("%s", query);

    query_records(records, num_records, query);

    return 0;
}