//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: retro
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
int num_records;

void add_record(char *line) {
    int i, j;
    char *field;

    for (i = 0; i < MAX_FIELD_SIZE; i++) {
        records[num_records].fields[i] = NULL;
    }

    field = strtok(line, ",");
    while (field!= NULL) {
        for (j = 0; j < num_records; j++) {
            if (records[j].fields[i] == NULL) {
                records[j].fields[i] = strdup(field);
                break;
            }
        }
        i++;
        field = strtok(NULL, ",");
    }

    num_records++;
}

void print_records() {
    int i, j;

    for (i = 0; i < num_records; i++) {
        for (j = 0; j < records[i].num_fields; j++) {
            printf("%s\t", records[i].fields[j]);
        }
        printf("\n");
    }
}

int main() {
    FILE *fp;
    char line[1024];

    fp = fopen("database.csv", "r");

    if (fp == NULL) {
        printf("Error: Could not open database file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        add_record(line);
    }

    fclose(fp);

    print_records();

    return 0;
}