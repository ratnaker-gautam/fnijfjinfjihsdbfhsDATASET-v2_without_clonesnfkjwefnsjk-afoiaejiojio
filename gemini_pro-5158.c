//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: Ada Lovelace
/**
 * Ada Lovelace-inspired C Database Simulation Example Program
 *
 * This program simulates a simple database system, complete with tables, records, and queries.
 * It is written in the style of Ada Lovelace, the pioneer of computer programming.
 *
 * The program first defines the structure of the tables, then populates them with data.
 * It then allows the user to perform queries on the data, such as finding all records that meet certain criteria.
 *
 * This program is a fun and educational way to learn about databases and programming in the style of Ada Lovelace.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure of a table
typedef struct table {
    char* name;
    int num_columns;
    char** column_names;
    int num_rows;
    char*** rows;
} table;

// Define the structure of a record
typedef struct record {
    char** values;
} record;

// Create a new table
table* create_table(char* name, int num_columns, char** column_names) {
    table* t = malloc(sizeof(table));
    t->name = name;
    t->num_columns = num_columns;
    t->column_names = column_names;
    t->num_rows = 0;
    t->rows = NULL;
    return t;
}

// Add a record to a table
void add_record(table* t, record* r) {
    t->rows = realloc(t->rows, (t->num_rows + 1) * sizeof(char**));
    t->rows[t->num_rows] = r->values;
    t->num_rows++;
}

// Find all records in a table that meet certain criteria
record** find_records(table* t, char* column_name, char* value) {
    int i, j;
    record** results = malloc(t->num_rows * sizeof(record*));
    int num_results = 0;
    for (i = 0; i < t->num_rows; i++) {
        for (j = 0; j < t->num_columns; j++) {
            if (strcmp(t->column_names[j], column_name) == 0 && strcmp(t->rows[i][j], value) == 0) {
                results[num_results] = t->rows[i];
                num_results++;
            }
        }
    }
    return results;
}

// Print the contents of a table
void print_table(table* t) {
    int i, j;
    printf("Table %s:\n", t->name);
    for (i = 0; i < t->num_columns; i++) {
        printf("%s\t", t->column_names[i]);
    }
    printf("\n");
    for (i = 0; i < t->num_rows; i++) {
        for (j = 0; j < t->num_columns; j++) {
            printf("%s\t", t->rows[i][j]);
        }
        printf("\n");
    }
}

// Main function
int main() {
    // Create a table of students
    table* students = create_table("students", 3, (char*[]) {"name", "age", "gpa"});

    // Add some records to the table
    record* r1 = malloc(sizeof(record));
    r1->values = (char*[]) {"Ada Lovelace", "27", "3.9"};
    add_record(students, r1);

    record* r2 = malloc(sizeof(record));
    r2->values = (char*[]) {"Charles Babbage", "79", "3.2"};
    add_record(students, r2);

    record* r3 = malloc(sizeof(record));
    r3->values = (char*[]) {"Grace Hopper", "85", "3.7"};
    add_record(students, r3);

    // Print the contents of the table
    print_table(students);

    // Find all students with a GPA greater than 3.5
    record** results = find_records(students, "gpa", "3.5");

    // Print the results
    printf("Students with a GPA greater than 3.5:\n");
    for (int i = 0; i < sizeof(results); i++) {
        printf("%s\n", results[i]->values[0]);
    }

    return 0;
}