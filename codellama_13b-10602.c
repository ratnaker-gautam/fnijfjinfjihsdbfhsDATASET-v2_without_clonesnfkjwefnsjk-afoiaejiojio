//Code Llama-13B DATASET v1.0 Category: Building a CSV Reader ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LEN 1024
#define MAX_FIELD_LEN 256

typedef struct {
    char field[MAX_FIELD_LEN];
    int field_len;
} field_t;

typedef struct {
    field_t fields[MAX_FIELD_LEN];
    int num_fields;
} row_t;

typedef struct {
    row_t rows[MAX_LINE_LEN];
    int num_rows;
} csv_t;

void parse_csv(const char *csv_string, csv_t *csv) {
    int i, j;
    char *line = strtok(csv_string, "\n");
    while (line != NULL) {
        char *field = strtok(line, ",");
        while (field != NULL) {
            int field_len = strlen(field);
            strncpy(csv->rows[csv->num_rows].fields[csv->rows[csv->num_rows].num_fields].field, field, field_len);
            csv->rows[csv->num_rows].fields[csv->rows[csv->num_rows].num_fields].field_len = field_len;
            csv->rows[csv->num_rows].num_fields++;
            field = strtok(NULL, ",");
        }
        csv->num_rows++;
        line = strtok(NULL, "\n");
    }
}

void print_csv(const csv_t *csv) {
    int i, j;
    for (i = 0; i < csv->num_rows; i++) {
        for (j = 0; j < csv->rows[i].num_fields; j++) {
            printf("%s,", csv->rows[i].fields[j].field);
        }
        printf("\n");
    }
}

int main() {
    char csv_string[] = "field1,field2,field3\nvalue1,value2,value3\nvalue4,value5,value6";
    csv_t csv;
    parse_csv(csv_string, &csv);
    print_csv(&csv);
    return 0;
}