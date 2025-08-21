//Falcon-180B DATASET v1.0 Category: Database querying ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ROWS 1000
#define MAX_COLS 1000
#define MAX_STR_LEN 1000

typedef struct {
    char *name;
    int age;
} Person;

void createTable(char *tableName, int numCols, char **colNames) {
    printf("CREATE TABLE %s (\n", tableName);
    for (int i = 0; i < numCols; i++) {
        printf("    %s TEXT\n", colNames[i]);
    }
    printf(");\n");
}

void insertRow(char *tableName, Person *person) {
    printf("INSERT INTO %s (name, age) VALUES ('%s', %d);\n", tableName, person->name, person->age);
}

void selectRows(char *tableName, char *colName, char *value) {
    printf("SELECT * FROM %s WHERE %s = '%s';\n", tableName, colName, value);
}

void updateRow(char *tableName, Person *person) {
    printf("UPDATE %s SET age = %d WHERE name = '%s';\n", tableName, person->age, person->name);
}

void deleteRow(char *tableName, char *colName, char *value) {
    printf("DELETE FROM %s WHERE %s = '%s';\n", tableName, colName, value);
}

int main() {
    char tableName[MAX_STR_LEN] = "people";
    int numCols = 2;
    char *colNames[MAX_COLS] = {"name", "age"};

    createTable(tableName, numCols, colNames);

    Person p1 = {"Alice", 25};
    Person p2 = {"Bob", 30};

    insertRow(tableName, &p1);
    insertRow(tableName, &p2);

    selectRows(tableName, "name", "Alice");
    selectRows(tableName, "age", "30");

    updateRow(tableName, &p1);

    deleteRow(tableName, "name", "Bob");

    return 0;
}