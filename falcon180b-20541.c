//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_ROWS 100
#define MAX_COLUMNS 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
    float salary;
} Person;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int num_rows;
    int num_columns;
    Person data[MAX_ROWS][MAX_COLUMNS];
} Database;

void init_database(Database* db) {
    db->num_rows = 0;
    db->num_columns = 0;
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLUMNS; j++) {
            db->data[i][j].age = 0;
            db->data[i][j].salary = 0.0;
        }
    }
}

void add_person(Database* db, char* name, int age, float salary) {
    strcpy(db->data[db->num_rows][0].name, name);
    db->data[db->num_rows][0].age = age;
    db->data[db->num_rows][0].salary = salary;
    db->num_rows++;
}

void print_database(Database* db) {
    printf("Name\tAge\tSalary\n");
    for (int i = 0; i < db->num_rows; i++) {
        printf("%s\t%d\t%.2f\n", db->data[i][0].name, db->data[i][0].age, db->data[i][0].salary);
    }
}

int main() {
    Database db;
    init_database(&db);

    add_person(&db, "John", 25, 50000.0);
    add_person(&db, "Jane", 30, 60000.0);
    add_person(&db, "Bob", 40, 70000.0);

    print_database(&db);

    return 0;
}