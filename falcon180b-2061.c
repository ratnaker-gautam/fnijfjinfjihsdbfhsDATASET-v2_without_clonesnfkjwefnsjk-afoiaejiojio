//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_COLUMNS 5
#define MAX_COLUMN_LENGTH 20

typedef struct {
    char data[MAX_RECORDS][MAX_COLUMNS][MAX_COLUMN_LENGTH];
    int num_records;
    int num_columns;
} Database;

void create_database(Database* db) {
    db->num_records = 0;
    db->num_columns = 0;
    for (int i = 0; i < MAX_RECORDS; i++) {
        for (int j = 0; j < MAX_COLUMNS; j++) {
            strcpy(db->data[i][j], "");
        }
    }
}

void add_column(Database* db, char* column_name) {
    if (db->num_columns >= MAX_COLUMNS) {
        printf("Error: Maximum number of columns reached.\n");
        return;
    }
    strcpy(db->data[0][db->num_columns], column_name);
    db->num_columns++;
}

void add_record(Database* db, int record_num, char* data) {
    if (record_num < 0 || record_num >= MAX_RECORDS) {
        printf("Error: Invalid record number.\n");
        return;
    }
    if (db->num_records >= MAX_RECORDS) {
        printf("Error: Maximum number of records reached.\n");
        return;
    }
    strcpy(db->data[record_num][0], data);
    db->num_records++;
}

void print_database(Database* db) {
    printf("+----+------------------+\n");
    for (int i = 0; i < db->num_columns; i++) {
        printf("| %s |", db->data[0][i]);
    }
    printf("|\n");
    printf("+----+------------------+\n");
    for (int i = 0; i < db->num_records; i++) {
        for (int j = 0; j < db->num_columns; j++) {
            printf("| %s |", db->data[i][j]);
        }
        printf("|\n");
    }
    printf("+----+------------------+\n");
}

int main() {
    Database db;
    create_database(&db);
    add_column(&db, "Name");
    add_column(&db, "Age");
    add_column(&db, "Gender");
    add_record(&db, 0, "John");
    add_record(&db, 1, "Jane");
    add_record(&db, 2, "Bob");
    print_database(&db);
    return 0;
}