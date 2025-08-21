//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 6
#define COLS 10
#define MAX_ELEMENTS 118

// Structure for each element in the periodic table
typedef struct {
    char symbol[3];
    char name[20];
    int atomicNumber;
    char category[10];
} Element;

// Function prototypes
void generateTable(Element table[ROWS][COLS]);
void printTable(Element table[ROWS][COLS]);
int compareElements(const void *a, const void *b);
void sortTable(Element table[ROWS][COLS]);
void quiz(Element table[ROWS][COLS]);

int main() {
    Element table[ROWS][COLS];
    generateTable(table);
    printTable(table);
    sortTable(table);
    quiz(table);
    return 0;
}

// Function to generate the periodic table with random elements
void generateTable(Element table[ROWS][COLS]) {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            table[i][j].atomicNumber = rand() % MAX_ELEMENTS + 1;
            strcpy(table[i][j].symbol, "???");
            strcpy(table[i][j].name, "Unknown");
            strcpy(table[i][j].category, "Unknown");
        }
    }
}

// Function to print the periodic table
void printTable(Element table[ROWS][COLS]) {
    printf("Periodic Table:\n");
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%-3s %-20s %d %-10s\n", table[i][j].symbol, table[i][j].name, table[i][j].atomicNumber, table[i][j].category);
        }
    }
}

// Function to sort the periodic table by atomic number
void sortTable(Element table[ROWS][COLS]) {
    qsort(table, ROWS * COLS, sizeof(Element), compareElements);
}

// Function to compare two elements by atomic number
int compareElements(const void *a, const void *b) {
    Element e1 = *(Element *)a;
    Element e2 = *(Element *)b;
    if (e1.atomicNumber > e2.atomicNumber) {
        return 1;
    } else if (e1.atomicNumber < e2.atomicNumber) {
        return -1;
    } else {
        return 0;
    }
}

// Function to quiz the user on the periodic table
void quiz(Element table[ROWS][COLS]) {
    int score = 0;
    int numQuestions = 10;
    char userAnswer[20];

    printf("Quiz:\n");
    for (int i = 0; i < numQuestions; i++) {
        int row = rand() % ROWS;
        int col = rand() % COLS;
        printf("What is the symbol for element %d? ", table[row][col].atomicNumber);
        scanf("%s", userAnswer);
        if (strcmp(userAnswer, table[row][col].symbol) == 0) {
            score++;
        }
    }

    printf("Your score is %d out of %d.\n", score, numQuestions);
}