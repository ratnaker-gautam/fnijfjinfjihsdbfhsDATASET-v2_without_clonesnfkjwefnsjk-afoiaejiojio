//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 100
#define MAX_LEN 100

typedef struct {
    char **data;
    int rows;
    int cols;
} Database;

void initialize_database(Database *db) {
    db->data = (char **)malloc(MAX_ROWS * sizeof(char *));
    db->rows = 0;
    db->cols = 0;
}

void add_row(Database *db, char *row) {
    db->data[db->rows] = (char *)malloc((strlen(row) + 1) * sizeof(char));
    strcpy(db->data[db->rows], row);
    db->rows++;
    if (db->cols == 0) {
        db->cols = strlen(row);
    } else if (strlen(row)!= db->cols) {
        printf("Error: Row length does not match column length.\n");
        exit(1);
    }
}

void print_database(Database *db) {
    for (int i = 0; i < db->rows; i++) {
        for (int j = 0; j < db->cols; j++) {
            printf("%c", db->data[i][j]);
        }
        printf("\n");
    }
}

void main() {
    Database db;
    initialize_database(&db);

    add_row(&db, "Name");
    add_row(&db, "Age");
    add_row(&db, "Gender");

    int choice;
    do {
        printf("\n1. Add Row\n2. Print Database\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            char row[MAX_LEN];
            printf("Enter row: ");
            scanf("%s", row);
            add_row(&db, row);
            break;
        case 2:
            print_database(&db);
            break;
        case 3:
            printf("Exiting...\n");
            break;
        default:
            printf("Invalid choice.\n");
        }
    } while (choice!= 3);
}