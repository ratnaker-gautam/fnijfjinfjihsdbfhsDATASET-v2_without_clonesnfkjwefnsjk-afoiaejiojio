//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_NAME_LENGTH 50
#define MAX_VALUE_LENGTH 100
#define MAX_ROWS 1000
#define MAX_COLUMNS 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Cell;

typedef struct {
    int numRows;
    int numCols;
    Cell cells[MAX_ROWS][MAX_COLUMNS];
} Table;

void generateRandomTable(Table *table) {
    srand(time(NULL));
    for (int i = 0; i < table->numRows; i++) {
        for (int j = 0; j < table->numCols; j++) {
            table->cells[i][j].name[0] = '\0';
            table->cells[i][j].value[0] = '\0';
        }
    }
    for (int i = 0; i < table->numRows; i++) {
        for (int j = 0; j < table->numCols; j++) {
            char name[MAX_NAME_LENGTH];
            char value[MAX_VALUE_LENGTH];
            int nameLen = rand() % MAX_NAME_LENGTH + 1;
            int valueLen = rand() % MAX_VALUE_LENGTH + 1;
            for (int k = 0; k < nameLen; k++) {
                name[k] = rand() % 26 + 'a';
            }
            for (int k = 0; k < valueLen; k++) {
                value[k] = rand() % 26 + 'a';
            }
            strcpy(table->cells[i][j].name, name);
            strcpy(table->cells[i][j].value, value);
        }
    }
}

void printTable(Table *table) {
    for (int i = 0; i < table->numRows; i++) {
        for (int j = 0; j < table->numCols; j++) {
            printf("%s\t%s\n", table->cells[i][j].name, table->cells[i][j].value);
        }
    }
}

int main() {
    Table table;
    table.numRows = rand() % MAX_ROWS + 1;
    table.numCols = rand() % MAX_COLUMNS + 1;
    generateRandomTable(&table);
    printTable(&table);
    return 0;
}