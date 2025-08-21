//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 100
#define MAX_NAME_LEN 50
#define MAX_VALUE_LEN 100

typedef struct {
    char name[MAX_NAME_LEN];
    char value[MAX_VALUE_LEN];
} Cell;

typedef struct {
    int num_rows;
    int num_cols;
    Cell data[MAX_ROWS][MAX_COLS];
} Table;

void init_table(Table* table) {
    table->num_rows = 0;
    table->num_cols = 0;
    memset(table->data, 0, sizeof(table->data));
}

int read_csv(FILE* fp, Table* table) {
    char line[1024];
    char* token;
    int row = 0;
    int col = 0;

    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, ",");

        while (token!= NULL) {
            if (col >= MAX_COLS) {
                printf("Error: Too many columns\n");
                return 1;
            }

            strncpy(table->data[row][col].name, token, MAX_NAME_LEN);
            table->data[row][col].name[MAX_NAME_LEN - 1] = '\0';

            token = strtok(NULL, ",");
            col++;
        }

        if (col > 0) {
            row++;
            col = 0;
        }
    }

    if (col > 0) {
        row++;
    }

    table->num_rows = row;
    table->num_cols = col;

    return 0;
}

int main() {
    Table table;
    FILE* fp;
    char filename[100];

    printf("Enter the name of the CSV file: ");
    scanf("%s", filename);

    fp = fopen(filename, "r");

    if (fp == NULL) {
        printf("Error: Could not open file\n");
        return 1;
    }

    init_table(&table);

    if (read_csv(fp, &table)!= 0) {
        fclose(fp);
        return 1;
    }

    fclose(fp);

    printf("Table:\n");
    for (int i = 0; i < table.num_rows; i++) {
        for (int j = 0; j < table.num_cols; j++) {
            printf("%s: %s\n", table.data[i][j].name, table.data[i][j].value);
        }
    }

    return 0;
}