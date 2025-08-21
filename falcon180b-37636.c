//Falcon-180B DATASET v1.0 Category: Database querying ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 10
#define MAX_COLS 10
#define MAX_ROWS_PER_PAGE 3
#define MAX_COLS_PER_PAGE 3

typedef struct {
    char name[MAX_COLS];
    int id;
} Record;

Record records[MAX_ROWS][MAX_COLS];
int num_rows, num_cols;

void initialize() {
    num_rows = 0;
    num_cols = 0;
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            records[i][j].id = -1;
        }
    }
}

void insert_record(char *name, int id) {
    if (num_rows == MAX_ROWS || num_cols == MAX_COLS) {
        printf("Error: Table is full.\n");
        return;
    }
    int row = num_rows;
    int col = num_cols;
    strcpy(records[row][col].name, name);
    records[row][col].id = id;
    num_cols++;
    if (num_cols == MAX_COLS) {
        num_cols = 0;
        num_rows++;
    }
}

void print_record(int row, int col) {
    if (row < 0 || row >= num_rows || col < 0 || col >= num_cols) {
        printf("Error: Invalid record.\n");
        return;
    }
    printf("%s %d\n", records[row][col].name, records[row][col].id);
}

void print_table() {
    int page_rows, page_cols;
    if (num_rows <= MAX_ROWS_PER_PAGE) {
        page_rows = num_rows;
        page_cols = num_cols;
    } else {
        page_rows = MAX_ROWS_PER_PAGE;
        page_cols = num_cols;
    }
    for (int i = 0; i < page_rows; i++) {
        for (int j = 0; j < page_cols; j++) {
            print_record(i, j);
        }
        printf("\n");
    }
}

int main() {
    initialize();
    insert_record("John", 1);
    insert_record("Jane", 2);
    insert_record("Bob", 3);
    insert_record("Alice", 4);
    print_table();
    return 0;
}