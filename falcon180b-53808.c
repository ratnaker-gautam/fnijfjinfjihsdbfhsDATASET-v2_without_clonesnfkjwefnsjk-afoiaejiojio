//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <math.h>

#define MAX_ROWS 100
#define MAX_COLS 100
#define MAX_NAME_LEN 50
#define MAX_VALUE_LEN 100

typedef struct {
    char name[MAX_NAME_LEN];
    char value[MAX_VALUE_LEN];
} Record;

typedef struct {
    Record records[MAX_ROWS][MAX_COLS];
    int num_rows;
    int num_cols;
} Database;

void init_database(Database *db) {
    db->num_rows = 0;
    db->num_cols = 0;
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            db->records[i][j].name[0] = '\0';
            db->records[i][j].value[0] = '\0';
        }
    }
}

void add_record(Database *db, char *name, char *value) {
    int row = db->num_rows;
    int col = db->num_cols;
    strcpy(db->records[row][col].name, name);
    strcpy(db->records[row][col].value, value);
    db->num_rows++;
    db->num_cols = col + 1;
}

void print_record(Record rec) {
    printf("Name: %s\nValue: %s\n", rec.name, rec.value);
}

void print_database(Database db) {
    for (int i = 0; i < db.num_rows; i++) {
        for (int j = 0; j < db.num_cols; j++) {
            print_record(db.records[i][j]);
        }
    }
}

int main() {
    Database db;
    init_database(&db);
    add_record(&db, "Name 1", "Value 1");
    add_record(&db, "Name 2", "Value 2");
    add_record(&db, "Name 3", "Value 3");
    print_database(db);
    return 0;
}