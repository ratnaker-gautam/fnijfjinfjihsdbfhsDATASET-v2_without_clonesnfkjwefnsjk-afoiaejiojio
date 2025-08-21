//Falcon2-11B DATASET v1.0 Category: Database Indexing System ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLUMNS 10
#define MAX_ROWS 100

typedef struct {
    char name[50];
    int id;
    int value;
} Record;

typedef struct {
    char name[50];
    int id;
} Column;

int main() {
    printf("Enter the number of columns in the database: ");
    int num_columns;
    scanf("%d", &num_columns);
    if (num_columns <= MAX_COLUMNS && num_columns > 0) {
        printf("Enter the names of the columns in the database (separated by commas): ");
        char columns[num_columns][50];
        fgets(columns, sizeof(columns), stdin);
        for (int i = 0; i < num_columns; i++) {
            strtok(columns[i], ",");
            Column* column = (Column*) malloc(sizeof(Column));
            strcpy(column->name, columns[i]);
            column->id = i;
        }
        printf("Enter the number of rows in the database: ");
        int num_rows;
        scanf("%d", &num_rows);
        if (num_rows <= MAX_ROWS && num_rows > 0) {
            printf("Enter the values of the rows in the database (separated by commas): ");
            char values[num_rows][50];
            fgets(values, sizeof(values), stdin);
            for (int i = 0; i < num_rows; i++) {
                strtok(values[i], ",");
                Record* record = (Record*) malloc(sizeof(Record));
                strcpy(record->name, columns[i]);
                record->id = i;
                record->value = atoi(strtok(NULL, ","));
            }
            printf("Index created successfully!\n");
        } else {
            printf("Invalid number of rows.\n");
        }
    } else {
        printf("Invalid number of columns or rows.\n");
    }
    return 0;
}