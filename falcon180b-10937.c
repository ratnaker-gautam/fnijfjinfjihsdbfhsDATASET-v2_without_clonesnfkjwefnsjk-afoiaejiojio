//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 100
#define MAX_DATA 1000

typedef struct {
    char data[MAX_DATA];
    int rows;
    int cols;
} Database;

void init_database(Database *db) {
    db->rows = 0;
    db->cols = 0;
    memset(db->data, '\0', MAX_DATA);
}

int add_row(Database *db) {
    if (db->rows >= MAX_ROWS) {
        printf("Error: Maximum number of rows reached.\n");
        return -1;
    }
    db->rows++;
    return 0;
}

int add_col(Database *db) {
    if (db->cols >= MAX_COLS) {
        printf("Error: Maximum number of columns reached.\n");
        return -1;
    }
    db->cols++;
    return 0;
}

int add_data(Database *db, int row, int col, char *data) {
    if (row >= db->rows || col >= db->cols) {
        printf("Error: Invalid row or column.\n");
        return -1;
    }
    strncat(db->data, data, MAX_DATA - strlen(db->data));
    return 0;
}

int main() {
    Database db;
    init_database(&db);

    int choice;
    do {
        printf("Choose an option:\n");
        printf("1. Add row\n");
        printf("2. Add column\n");
        printf("3. Add data\n");
        printf("4. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                if (add_row(&db)!= 0) {
                    exit(1);
                }
                break;
            case 2:
                if (add_col(&db)!= 0) {
                    exit(1);
                }
                break;
            case 3:
                int row, col;
                char data[MAX_DATA];
                printf("Enter row number: ");
                scanf("%d", &row);
                printf("Enter column number: ");
                scanf("%d", &col);
                printf("Enter data: ");
                scanf("%s", data);
                if (add_data(&db, row, col, data)!= 0) {
                    exit(1);
                }
                break;
            case 4:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 4);

    return 0;
}