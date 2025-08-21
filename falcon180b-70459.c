//Falcon-180B DATASET v1.0 Category: Database querying ; Style: shape shifting
#include <stdio.h>

#define MAX_ROWS 10
#define MAX_COLUMNS 10

typedef struct {
    char data[MAX_ROWS][MAX_COLUMNS];
    int rowCount;
    int columnCount;
} Table;

Table createTable() {
    Table table = { { { '\0' } }, 0, 0 };
    return table;
}

void addRow(Table* table, char* rowData) {
    int rowIndex = table->rowCount;
    int columnIndex = 0;
    for (int i = 0; i < strlen(rowData); i++) {
        table->data[rowIndex][columnIndex++] = rowData[i];
        if (columnIndex == MAX_COLUMNS) {
            columnIndex = 0;
            rowIndex++;
        }
    }
    table->rowCount++;
}

void printTable(Table table) {
    for (int i = 0; i < table.rowCount; i++) {
        for (int j = 0; j < table.columnCount; j++) {
            printf("%c", table.data[i][j]);
        }
        printf("\n");
    }
}

int main() {
    Table table = createTable();
    char row1[] = "John";
    char row2[] = "Doe";
    char row3[] = "Jane";
    char row4[] = "Doe";
    addRow(&table, row1);
    addRow(&table, row2);
    addRow(&table, row3);
    addRow(&table, row4);
    printTable(table);
    return 0;
}