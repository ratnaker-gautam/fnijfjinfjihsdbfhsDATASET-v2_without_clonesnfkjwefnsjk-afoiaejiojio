//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define ROWS 7
#define COLS 10

void drawTable();
void fillTable();
int getElement();
void sortTable();
void printTable();

int main() {
    srand(time(NULL));
    int table[ROWS][COLS];
    fillTable(table);
    sortTable(table);
    drawTable();
    printTable(table);
    return 0;
}

void drawTable() {
    printf("\n");
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf(" %c ", 'A' + i * 10 + j);
        }
        printf("\n");
    }
}

void fillTable(int table[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            table[i][j] = getElement();
        }
    }
}

int getElement() {
    int element;
    do {
        element = rand() % 118 + 1;
    } while (element == 1 || element == 2);
    return element;
}

void sortTable(int table[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS - 1; j++) {
            for (int k = j + 1; k < COLS; k++) {
                if (table[i][j] > table[i][k]) {
                    int temp = table[i][j];
                    table[i][j] = table[i][k];
                    table[i][k] = temp;
                }
            }
        }
    }
}

void printTable(int table[ROWS][COLS]) {
    printf("\n");
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", table[i][j]);
        }
        printf("\n");
    }
}