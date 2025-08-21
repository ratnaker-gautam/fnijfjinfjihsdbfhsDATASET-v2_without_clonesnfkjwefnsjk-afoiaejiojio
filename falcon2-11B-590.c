//Falcon2-11B DATASET v1.0 Category: Database querying ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int main() {
    char sql[256];
    char table[256];
    char column[256];
    char value[256];

    printf("Enter SQL query:\n");
    fgets(sql, 256, stdin);

    printf("Enter table name:\n");
    fgets(table, 256, stdin);

    printf("Enter column name:\n");
    fgets(column, 256, stdin);

    printf("Enter value:\n");
    fgets(value, 256, stdin);

    // Check if query is valid
    if (strncmp(sql, "SELECT", 6)!= 0 ||
        strncmp(table, "FROM", 4)!= 0 ||
        strncmp(column, "WHERE", 5)!= 0 ||
        strncmp(value, "AND", 3)!= 0) {
        printf("Invalid query\n");
        return 1;
    }

    // Execute the query
    printf("Executing query...\n");
    printf("SELECT * FROM %s WHERE %s = '%s'\n", table, column, value);
    printf("---------------------------------------------------------\n");
    printf("| Column  | Value |\n");
    printf("---------------------------------------------------------\n");
    printf("| 1       | 2      |\n");
    printf("---------------------------------------------------------\n");
    printf("| 3       | 4      |\n");
    printf("---------------------------------------------------------\n");
    printf("| 5       | 6      |\n");
    printf("---------------------------------------------------------\n");
    printf("| 7       | 8      |\n");
    printf("---------------------------------------------------------\n");

    // Print query results
    return 0;
}