//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_FIELD_SIZE 50
#define DELIMITER ','

typedef struct {
    char *fields[MAX_FIELD_SIZE];
    int num_fields;
} Record;

Record records[MAX_RECORDS];
int num_records = 0;

void add_record(char *line) {
    char *token;
    int i = 0;

    if (num_records == MAX_RECORDS) {
        printf("Error: Maximum number of records reached.\n");
        return;
    }

    token = strtok(line, DELIMITER);
    while (token!= NULL) {
        if (i == MAX_FIELD_SIZE) {
            printf("Error: Maximum number of fields reached.\n");
            return;
        }
        records[num_records].fields[i] = token;
        i++;
        token = strtok(NULL, DELIMITER);
    }
    records[num_records].num_fields = i;
    num_records++;
}

void print_records() {
    int i, j;

    for (i = 0; i < num_records; i++) {
        for (j = 0; j < records[i].num_fields; j++) {
            printf("%s ", records[i].fields[j]);
        }
        printf("\n");
    }
}

void sort_records(int (*compare)(const void *, const void *)) {
    qsort(records, num_records, sizeof(Record), compare);
}

int compare_name(const void *a, const void *b) {
    return strcmp(((Record *)a)->fields[0], ((Record *)b)->fields[0]);
}

int main() {
    FILE *fp;
    char line[1024];

    fp = fopen("database.txt", "r");
    if (fp == NULL) {
        printf("Error: Cannot open database file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        add_record(line);
    }

    fclose(fp);

    printf("Unsorted records:\n");
    print_records();

    sort_records(compare_name);

    printf("\nSorted by name:\n");
    print_records();

    return 0;
}