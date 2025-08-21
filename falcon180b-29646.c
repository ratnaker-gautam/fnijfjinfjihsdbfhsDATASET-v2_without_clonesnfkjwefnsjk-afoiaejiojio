//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_RECORDS 100
#define MAX_FIELD_SIZE 80
#define DELIMITER ','

typedef struct {
    char *fields[MAX_FIELD_SIZE];
} Record;

void read_csv(FILE *fp, Record *record) {
    int i = 0;
    char line[MAX_FIELD_SIZE * MAX_FIELD_SIZE];
    char *token;

    fgets(line, sizeof(line), fp);
    token = strtok(line, DELIMITER);

    while (token!= NULL && i < MAX_FIELD_SIZE) {
        record->fields[i] = malloc(strlen(token) + 1);
        strcpy(record->fields[i], token);
        i++;
        token = strtok(NULL, DELIMITER);
    }
}

void write_csv(FILE *fp, Record *record) {
    int i;

    for (i = 0; i < MAX_FIELD_SIZE && record->fields[i]!= NULL; i++) {
        fprintf(fp, "%s", record->fields[i]);
        if (i < MAX_FIELD_SIZE - 1) {
            fprintf(fp, ",");
        }
    }
    fprintf(fp, "\n");
}

int main() {
    FILE *fp;
    Record record;

    fp = fopen("database.csv", "r+");

    if (fp == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgetc(fp)!= EOF) {
        memset(&record, 0, sizeof(record));
        read_csv(fp, &record);
        write_csv(fp, &record);
    }

    fclose(fp);

    return 0;
}