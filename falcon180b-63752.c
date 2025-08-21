//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>
#include <string.h>

#define MAX_LENGTH 1000
#define MAX_OPERATORS 100

char input[MAX_LENGTH];
char operators[MAX_OPERATORS][MAX_LENGTH];
int operatorCount;

int isOperator(char *op) {
    return strcmp(op, "+") == 0 || strcmp(op, "-") == 0 || strcmp(op, "*") == 0 || strcmp(op, "/") == 0;
}

int isNumber(char *num) {
    while (*num!= '\0') {
        if (!isdigit(*num)) {
            return 0;
        }
        num++;
    }
    return 1;
}

int isVariable(char *var) {
    while (*var!= '\0') {
        if (!isalpha(*var)) {
            return 0;
        }
        var++;
    }
    return 1;
}

void addOperator(char *op) {
    if (operatorCount >= MAX_OPERATORS) {
        printf("Error: Too many operators.\n");
        exit(1);
    }
    strcpy(operators[operatorCount], op);
    operatorCount++;
}

int main() {
    printf("Enter an expression:\n");
    fgets(input, MAX_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0';

    char *token = strtok(input, " ");
    while (token!= NULL) {
        if (isOperator(token)) {
            addOperator(token);
        } else if (isNumber(token)) {
            printf("%.0f ", atof(token));
        } else if (isVariable(token)) {
            printf("%s ", token);
        }
        token = strtok(NULL, " ");
    }

    for (int i = 0; i < operatorCount; i++) {
        printf("%s ", operators[i]);
    }

    return 0;
}