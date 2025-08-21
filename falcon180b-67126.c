//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ROWS 1000
#define MAX_COLS 1000
#define MAX_DATA 1000

typedef struct {
    char *data[MAX_ROWS][MAX_COLS];
    int num_rows;
    int num_cols;
} Database;

void init_database(Database *db) {
    db->num_rows = 0;
    db->num_cols = 0;
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            db->data[i][j] = NULL;
        }
    }
}

void add_row(Database *db, char *row_data, int num_cols) {
    db->num_rows++;
    char **data = db->data[db->num_rows - 1];
    for (int i = 0; i < num_cols; i++) {
        data[i] = row_data + (i * MAX_DATA);
    }
}

int main() {
    Database db;
    init_database(&db);

    char input_line[MAX_DATA];
    while (fgets(input_line, MAX_DATA, stdin)!= NULL) {
        char *token = strtok(input_line, ",");
        int num_cols = 0;
        while (token!= NULL) {
            num_cols++;
            token = strtok(NULL, ",");
        }

        char *row_data = malloc(num_cols * MAX_DATA);
        strcpy(row_data, input_line);

        add_row(&db, row_data, num_cols);
    }

    return 0;
}