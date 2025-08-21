//Falcon-180B DATASET v1.0 Category: Database querying ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_SIZE 50
#define MAX_AGE 120

typedef struct {
    char name[MAX_NAME_SIZE];
    int age;
} Person;

void create_table(FILE* fp) {
    fprintf(fp, "CREATE TABLE IF NOT EXISTS people (\n");
    fprintf(fp, "    id INTEGER PRIMARY KEY,\n");
    fprintf(fp, "    name TEXT NOT NULL,\n");
    fprintf(fp, "    age INTEGER NOT NULL\n");
    fprintf(fp, ");\n");
}

void insert_person(FILE* fp, const char* name, int age) {
    fprintf(fp, "INSERT INTO people (name, age) VALUES ('%s', %d);\n", name, age);
}

void select_all_people(FILE* fp) {
    fprintf(fp, "SELECT * FROM people;\n");
}

void select_people_by_age(FILE* fp, int min_age, int max_age) {
    fprintf(fp, "SELECT * FROM people WHERE age BETWEEN %d AND %d;\n", min_age, max_age);
}

int main() {
    FILE* fp = fopen("database.sql", "w");

    if (fp == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }

    create_table(fp);
    insert_person(fp, "Alice", 25);
    insert_person(fp, "Bob", 30);
    insert_person(fp, "Charlie", 35);
    fclose(fp);

    fp = fopen("database.sql", "r");

    if (fp == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }

    select_all_people(fp);
    select_people_by_age(fp, 25, 35);

    fclose(fp);

    return 0;
}