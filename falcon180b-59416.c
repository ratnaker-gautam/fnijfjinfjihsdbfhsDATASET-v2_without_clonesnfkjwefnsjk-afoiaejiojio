//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 100
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    int age;
    float grade;
} Record;

typedef struct {
    Record data[MAX_ROWS][MAX_COLS];
    int num_rows;
    int num_cols;
} Database;

void init_database(Database* db) {
    db->num_rows = 0;
    db->num_cols = 0;
}

int add_record(Database* db, char* name, int age, float grade) {
    if (db->num_rows >= MAX_ROWS || db->num_cols >= MAX_COLS) {
        printf("Error: Database is full.\n");
        return -1;
    }

    int row = db->num_rows;
    int col = db->num_cols;

    strcpy(db->data[row][col].name, name);
    db->data[row][col].age = age;
    db->data[row][col].grade = grade;

    db->num_rows++;
    db->num_cols++;

    return 0;
}

int search_record(Database* db, char* name) {
    for (int i = 0; i < db->num_rows; i++) {
        for (int j = 0; j < db->num_cols; j++) {
            if (strcmp(db->data[i][j].name, name) == 0) {
                printf("Name: %s\n", db->data[i][j].name);
                printf("Age: %d\n", db->data[i][j].age);
                printf("Grade: %.2f\n", db->data[i][j].grade);
                return 0;
            }
        }
    }

    printf("Record not found.\n");
    return -1;
}

int main() {
    Database db;
    init_database(&db);

    add_record(&db, "John Doe", 25, 85.5);
    add_record(&db, "Jane Smith", 30, 90.0);

    search_record(&db, "John Doe");
    search_record(&db, "Jane Smith");
    search_record(&db, "Unknown");

    return 0;
}