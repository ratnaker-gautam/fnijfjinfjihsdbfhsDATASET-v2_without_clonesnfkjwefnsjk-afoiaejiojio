//MISTRAL-7B DATASET v1.0 Category: Building a CSV Reader ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FIELDS 10
#define MAX_FIELD_LEN 100
#define MAX_ROWS 100

typedef struct {
    char fields[MAX_FIELDS][MAX_FIELD_LEN];
} Row;

void parse_line(char *line, Row *row) {
    char *token, *field;
    int i = 0;

    memset(row->fields, 0, sizeof(row->fields));

    token = strtok(line, ",");
    while (token != NULL) {
        field = token;
        strcpy(row->fields[i], field);
        i++;
        if (i >= MAX_FIELDS)
            break;

        token = strtok(NULL, ",");
    }
}

int main() {
    FILE *csv_file;
    Row rows[MAX_ROWS];
    char line[MAX_FIELD_LEN];

    csv_file = fopen("romantic_data.csv", "r");
    if (csv_file == NULL) {
        fprintf(stderr, "Failed to open file\n");
        return 1;
    }

    int row_num = 0;
    while (fgets(line, sizeof(line), csv_file) != NULL) {
        parse_line(line, &rows[row_num]);
        printf("Row %d:\n", row_num + 1);
        for (int i = 0; i < MAX_FIELDS; i++) {
            printf("%s ", rows[row_num].fields[i]);
        }
        printf("\n");
        row_num++;
        if (row_num >= MAX_ROWS)
            break;
    }

    fclose(csv_file);

    return 0;
}