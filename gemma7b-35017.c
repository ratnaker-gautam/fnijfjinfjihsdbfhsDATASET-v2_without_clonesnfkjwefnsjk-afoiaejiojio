//Gemma-7B DATASET v1.0 Category: Building a CSV Reader ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 20

typedef struct CSV_Node {
    char **data;
    struct CSV_Node *next;
} CSV_Node;

CSV_Node *createCSVNode(int rows, int cols) {
    CSV_Node *node = (CSV_Node *)malloc(sizeof(CSV_Node));
    node->data = (char **)malloc(sizeof(char *) * rows);
    for (int i = 0; i < rows; i++) {
        node->data[i] = (char *)malloc(sizeof(char) * cols);
    }
    node->next = NULL;
    return node;
}

void readCSVFile(char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return;
    }

    char line[MAX_ROWS][MAX_COLS];
    int row = 0;
    while (fgets(line[row], MAX_COLS, fp) != NULL) {
        row++;
    }

    fclose(fp);

    CSV_Node *head = createCSVNode(row, MAX_COLS);
    fp = fopen(filename, "r");

    row = 0;
    while (fgets(line[row], MAX_COLS, fp) != NULL) {
        int col = 0;
        for (char *p = line[row]; *p != '\0'; p++) {
            head->data[row][col++] = *p;
        }
        row++;
    }

    fclose(fp);
}

int main() {
    readCSVFile("test.csv");
    return 0;
}