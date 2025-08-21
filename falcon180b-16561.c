//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 100
#define MAX_DATA_LEN 50

// Node structure for linked list implementation of rows
typedef struct row_node {
    char data[MAX_DATA_LEN];
    struct row_node* next;
} RowNode;

// Table structure
typedef struct {
    int num_rows;
    int num_cols;
    RowNode* rows[MAX_ROWS];
} Table;

// Function prototypes
void init_table(Table* t);
void add_row(Table* t, char* data);
void print_table(Table* t);

int main() {
    Table t;
    init_table(&t);

    add_row(&t, "Name");
    add_row(&t, "Age");
    add_row(&t, "Gender");

    add_row(&t, "John");
    add_row(&t, "25");
    add_row(&t, "Male");

    add_row(&t, "Jane");
    add_row(&t, "30");
    add_row(&t, "Female");

    print_table(&t);

    return 0;
}

void init_table(Table* t) {
    t->num_rows = 0;
    t->num_cols = 0;
    for (int i = 0; i < MAX_ROWS; i++) {
        t->rows[i] = NULL;
    }
}

void add_row(Table* t, char* data) {
    RowNode* new_row = (RowNode*)malloc(sizeof(RowNode));
    strcpy(new_row->data, data);
    new_row->next = NULL;

    if (t->num_rows == 0) {
        t->rows[0] = new_row;
    } else {
        RowNode* last_row = t->rows[t->num_rows - 1];
        last_row->next = new_row;
    }

    t->num_rows++;
    t->num_cols = strlen(data);
}

void print_table(Table* t) {
    for (int i = 0; i < t->num_rows; i++) {
        RowNode* row = t->rows[i];
        int j;
        for (j = 0; j < t->num_cols; j++) {
            printf("%s ", row->data);
            row = row->next;
        }
        printf("\n");
    }
}