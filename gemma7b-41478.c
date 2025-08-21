//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 256

typedef struct CalculatorState {
    char buffer[MAX_BUFFER_SIZE];
    int pos;
    int historySize;
    char history[MAX_BUFFER_SIZE][MAX_BUFFER_SIZE];
    int historyIndex;
} CalculatorState;

CalculatorState calculatorState;

void initCalculatorState() {
    calculatorState.pos = 0;
    calculatorState.historySize = 0;
    calculatorState.historyIndex = 0;
    calculatorState.buffer[0] = '\0';
}

void addToHistory(char *expr) {
    if (calculatorState.historySize >= calculatorState.historyIndex) {
        calculatorState.historyIndex++;
        if (calculatorState.historySize >= MAX_BUFFER_SIZE) {
            return;
        }
    }

    strcpy(calculatorState.history[calculatorState.historyIndex], expr);
    calculatorState.historySize++;
}

void displayHistory() {
    for (int i = 0; i < calculatorState.historySize; i++) {
        printf("%s\n", calculatorState.history[i]);
    }
}

int main() {
    initCalculatorState();

    char input[MAX_BUFFER_SIZE];
    printf("Enter an expression: ");
    scanf("%s", input);

    addToHistory(input);

    printf("Expression history:\n");
    displayHistory();

    return 0;
}