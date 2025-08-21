//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 100
#define MAX_DATA_SIZE 1000

typedef struct {
    int num_rows;
    int num_cols;
    char data[MAX_DATA_SIZE];
} Record;

void init_record(Record *record) {
    record->num_rows = 0;
    record->num_cols = 0;
    memset(record->data, 0, MAX_DATA_SIZE);
}

int main() {
    FILE *fp;
    char line[MAX_DATA_SIZE];
    Record record;
    init_record(&record);

    fp = fopen("database.txt", "r");
    if (fp == NULL) {
        printf("Error opening database file.\n");
        exit(1);
    }

    while (fgets(line, MAX_DATA_SIZE, fp)!= NULL) {
        char *token = strtok(line, ",");
        if (token == NULL) {
            continue;
        }

        if (record.num_rows >= MAX_ROWS) {
            printf("Error: Maximum number of rows exceeded.\n");
            exit(1);
        }

        if (record.num_cols >= MAX_COLS) {
            printf("Error: Maximum number of columns exceeded.\n");
            exit(1);
        }

        strncpy(record.data + record.num_cols * record.num_rows, token, MAX_DATA_SIZE - record.num_cols * record.num_rows);
        record.num_cols++;

        token = strtok(NULL, ",");
        if (token == NULL) {
            continue;
        }

        strncpy(record.data + record.num_cols * (record.num_rows - 1), token, MAX_DATA_SIZE - record.num_cols * (record.num_rows - 1));
        record.num_rows++;
    }

    fclose(fp);

    printf("Database loaded successfully.\n");
    printf("Number of rows: %d\n", record.num_rows);
    printf("Number of columns: %d\n", record.num_cols);

    return 0;
}