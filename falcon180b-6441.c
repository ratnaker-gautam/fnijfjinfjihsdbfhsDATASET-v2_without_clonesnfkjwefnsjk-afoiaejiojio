//Falcon-180B DATASET v1.0 Category: Syntax parsing ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>

#define MAX_VARIABLES 10
#define MAX_TERMS 100

typedef struct {
    char name[20];
    int value;
} Variable;

typedef struct {
    int coefficient;
    Variable *variable;
} Term;

void add_variable(Variable *variables, int count, char name[], int value) {
    if (count >= MAX_VARIABLES) {
        printf("Error: Maximum number of variables reached.\n");
        exit(1);
    }
    strcpy(variables[count].name, name);
    variables[count].value = value;
    count++;
}

void add_term(Term *terms, int count, int coefficient, Variable *variable) {
    if (count >= MAX_TERMS) {
        printf("Error: Maximum number of terms reached.\n");
        exit(1);
    }
    terms[count].coefficient = coefficient;
    terms[count].variable = variable;
    count++;
}

int main() {
    int count = 0;
    Variable variables[MAX_VARIABLES];
    Term terms[MAX_TERMS];

    add_variable(variables, count, "x", 1);
    add_variable(variables, count, "y", 2);
    add_variable(variables, count, "z", 3);

    add_term(terms, count, 1, &variables[0]);
    add_term(terms, count, 2, &variables[1]);
    add_term(terms, count, 3, &variables[2]);

    for (int i = 0; i < count; i++) {
        printf("%s = %d\n", variables[i].name, variables[i].value);
    }

    for (int i = 0; i < count; i++) {
        printf("%d*%s + ", terms[i].coefficient, variables[terms[i].variable - variables].name);
    }

    return 0;
}