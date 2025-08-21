//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 100
#define MAX_DATA_SIZE 100

typedef struct {
    char name[MAX_DATA_SIZE];
    int age;
    float salary;
} Record;

typedef struct {
    int num_rows;
    int num_cols;
    Record data[MAX_ROWS][MAX_COLS];
} Database;

void create_table(Database *db, int num_rows, int num_cols) {
    db->num_rows = num_rows;
    db->num_cols = num_cols;
    for (int i = 0; i < num_rows; i++) {
        for (int j = 0; j < num_cols; j++) {
            db->data[i][j].age = 0;
            db->data[i][j].salary = 0.0;
            db->data[i][j].name[0] = '\0';
        }
    }
}

void insert_record(Database *db, int row, int col, char *name, int age, float salary) {
    if (row >= 0 && row < db->num_rows && col >= 0 && col < db->num_cols) {
        strcpy(db->data[row][col].name, name);
        db->data[row][col].age = age;
        db->data[row][col].salary = salary;
    } else {
        printf("Invalid row or column\n");
    }
}

void print_database(Database *db) {
    for (int i = 0; i < db->num_rows; i++) {
        for (int j = 0; j < db->num_cols; j++) {
            printf("%s %d %.2f\n", db->data[i][j].name, db->data[i][j].age, db->data[i][j].salary);
        }
        printf("\n");
    }
}

int main() {
    Database db;
    create_table(&db, 3, 3);
    insert_record(&db, 0, 0, "John", 25, 50000.50);
    insert_record(&db, 1, 1, "Jane", 30, 60000.75);
    insert_record(&db, 2, 2, "Bob", 40, 70000.00);
    print_database(&db);
    return 0;
}