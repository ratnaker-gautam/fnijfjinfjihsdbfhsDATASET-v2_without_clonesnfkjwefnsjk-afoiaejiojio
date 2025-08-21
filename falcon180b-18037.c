//Falcon-180B DATASET v1.0 Category: Database querying ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_ROWS 1000
#define MAX_COLUMNS 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
    float height;
    char occupation[MAX_NAME_LENGTH];
} Person;

typedef struct {
    Person data[MAX_ROWS];
    int num_rows;
    int num_columns;
} Table;

void create_table(Table* table) {
    table->num_rows = 0;
    table->num_columns = 4;
}

void add_row(Table* table, const char* name, int age, float height, const char* occupation) {
    if (table->num_rows >= MAX_ROWS) {
        printf("Error: Table is full.\n");
        return;
    }

    Person row = {
       .name = name,
       .age = age,
       .height = height,
       .occupation = occupation
    };

    strncpy(table->data[table->num_rows].name, name, MAX_NAME_LENGTH);
    table->data[table->num_rows].age = age;
    table->data[table->num_rows].height = height;
    strncpy(table->data[table->num_rows].occupation, occupation, MAX_NAME_LENGTH);

    table->num_rows++;
}

void print_table(const Table* table) {
    printf("+----+-----+--------+-----------------\n");
    printf("| %9s | %8s | %10s | %20s |\n", "Name", "Age", "Height", "Occupation");
    printf("+----+-----+--------+-----------------\n");

    for (int i = 0; i < table->num_rows; i++) {
        printf("| %9s | %8d | %10.2f | %20s |\n",
               table->data[i].name,
               table->data[i].age,
               table->data[i].height,
               table->data[i].occupation);
    }

    printf("+----+-----+--------+-----------------\n");
}

int main() {
    Table table;
    create_table(&table);

    add_row(&table, "Sir Lancelot", 35, 1.85, "Knight");
    add_row(&table, "King Arthur", 50, 1.80, "Monarch");
    add_row(&table, "Merlin", 150, 1.70, "Wizard");

    print_table(&table);

    return 0;
}