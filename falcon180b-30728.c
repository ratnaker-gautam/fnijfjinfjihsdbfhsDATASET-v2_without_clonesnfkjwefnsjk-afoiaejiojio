//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_ELEMENTS 118
#define MAX_NAME_LENGTH 50
#define MAX_SYMBOL_LENGTH 3
#define MAX_ATOMIC_NUMBER_LENGTH 3
#define MAX_PERIODIC_TABLE_ROWS 8
#define MAX_PERIODIC_TABLE_COLUMNS 18

typedef struct {
    char name[MAX_NAME_LENGTH];
    char symbol[MAX_SYMBOL_LENGTH];
    int atomicNumber;
} Element;

Element elements[MAX_ELEMENTS];

void generatePeriodicTable(void) {
    int i, j;
    for (i = 0; i < MAX_PERIODIC_TABLE_ROWS; i++) {
        for (j = 0; j < MAX_PERIODIC_TABLE_COLUMNS; j++) {
            printf("  ");
        }
        printf("\n");
    }

    printf("+----+----------------+----------------+--------+\n");
    printf("| #  | Element Name    | Symbol         | Atomic #|\n");
    printf("+----+----------------+----------------+--------+\n");

    for (i = 0; i < MAX_ELEMENTS; i++) {
        printf("| %2d | %-14s | %-3s | %3d |\n", i + 1, elements[i].name, elements[i].symbol, elements[i].atomicNumber);
        if ((i + 1) % MAX_PERIODIC_TABLE_COLUMNS == 0) {
            printf("\n");
        }
    }
}

void loadElements(void) {
    FILE *file;
    char line[MAX_NAME_LENGTH];
    int i = 0;

    file = fopen("elements.txt", "r");
    if (file == NULL) {
        printf("Error loading elements.\n");
        exit(1);
    }

    while (fgets(line, MAX_NAME_LENGTH, file)!= NULL) {
        if (i >= MAX_ELEMENTS) {
            printf("Error: Too many elements.\n");
            exit(1);
        }

        strcpy(elements[i].name, line);
        strcpy(elements[i].symbol, "");
        elements[i].atomicNumber = 0;

        char *symbolStart = strchr(line, '(');
        if (symbolStart!= NULL) {
            symbolStart++;
            int symbolLength = strlen(symbolStart);
            if (symbolLength > MAX_SYMBOL_LENGTH) {
                printf("Error: Symbol too long.\n");
                exit(1);
            }

            strncpy(elements[i].symbol, symbolStart, MAX_SYMBOL_LENGTH);
            elements[i].symbol[MAX_SYMBOL_LENGTH - 1] = '\0';

            char *atomicNumberStart = strchr(line, ')');
            if (atomicNumberStart!= NULL) {
                atomicNumberStart++;
                int atomicNumberLength = strlen(atomicNumberStart);
                if (atomicNumberLength > MAX_ATOMIC_NUMBER_LENGTH) {
                    printf("Error: Atomic number too long.\n");
                    exit(1);
                }

                elements[i].atomicNumber = atoi(atomicNumberStart);
            }
        }

        i++;
    }

    fclose(file);
}

int main(void) {
    srand(time(NULL));

    loadElements();
    generatePeriodicTable();

    return 0;
}