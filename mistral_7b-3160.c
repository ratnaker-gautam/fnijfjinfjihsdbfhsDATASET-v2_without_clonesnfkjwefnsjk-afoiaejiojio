//MISTRAL-7B DATASET v1.0 Category: Building a CSV Reader ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    int col;
    char *str;
} CSVCell;

typedef struct {
    int top;
    CSVCell cells[1024];
} CSVStack;

void push(CSVStack *stack, int col, const char *str) {
    if (stack->top >= 1024) {
        fprintf(stderr, "Stack overflow\n");
        exit(1);
    }
    stack->cells[stack->top++].col = col;
    stack->cells[stack->top].str = strdup(str);
}

CSVCell pop(CSVStack *stack) {
    if (stack->top <= 0) {
        fprintf(stderr, "Stack underflow\n");
        exit(1);
    }
    CSVCell cell = stack->cells[--stack->top];
    free(cell.str);
    return cell;
}

void TuringCSVReader(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Cannot open file");
        exit(1);
    }

    CSVStack stack;
    stack.top = 0;

    char buffer[1024];
    int col = 0;
    while (fgets(buffer, sizeof(buffer), file)) {
        char *token = strtok(buffer, ",");
        if (token) {
            push(&stack, col++, token);
        }
    }

    if (feof(file)) {
        if (ferror(file)) {
            perror("Error reading file");
            exit(1);
        }
    }

    fclose(file);

    printf("CSV contents:\n");
    while (stack.top) {
        CSVCell cell = pop(&stack);
        printf("%d: %s\n", cell.col, cell.str);
    }
}

int main() {
    const char *filename = "example.csv";
    TuringCSVReader(filename);
    return 0;
}