//Falcon-180B DATASET v1.0 Category: Building a CSV Reader ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELDS 100

typedef struct {
    char *data;
    int len;
} field_t;

typedef struct {
    int num_fields;
    field_t fields[MAX_FIELDS];
} row_t;

typedef struct {
    int num_rows;
    row_t rows[MAX_FIELDS];
} csv_t;

void csv_init(csv_t *csv) {
    csv->num_rows = 0;
}

int csv_read(csv_t *csv, const char *filename) {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    char *token;
    int i, j;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error opening file %s\n", filename);
        return -1;
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        i = 0;
        j = 0;
        while ((token = strtok(line, ","))!= NULL) {
            if (i >= MAX_FIELDS) {
                printf("Too many fields in line %d\n", csv->num_rows + 1);
                fclose(fp);
                return -1;
            }
            csv->rows[csv->num_rows].fields[i].data = token;
            csv->rows[csv->num_rows].fields[i].len = strlen(token);
            i++;
        }
        csv->num_rows++;
    }

    fclose(fp);
    return 0;
}

void csv_print(csv_t *csv) {
    int i, j;

    for (i = 0; i < csv->num_rows; i++) {
        for (j = 0; j < csv->rows[i].num_fields; j++) {
            printf("%s ", csv->rows[i].fields[j].data);
        }
        printf("\n");
    }
}

int main(int argc, char *argv[]) {
    csv_t csv;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    csv_init(&csv);

    if (csv_read(&csv, argv[1])!= 0) {
        return 1;
    }

    csv_print(&csv);

    return 0;
}