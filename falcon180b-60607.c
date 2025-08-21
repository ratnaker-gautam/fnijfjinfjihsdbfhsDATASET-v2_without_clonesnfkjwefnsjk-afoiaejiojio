//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_VARIABLES 10

typedef struct {
    char name[20];
    double value;
} Variable;

Variable variables[MAX_VARIABLES];
int numVariables = 0;

void addVariable(char* name, double value) {
    if (numVariables >= MAX_VARIABLES) {
        printf("Error: Maximum number of variables reached.\n");
        exit(1);
    }
    strcpy(variables[numVariables].name, name);
    variables[numVariables].value = value;
    numVariables++;
}

void printVariables() {
    printf("Variables:\n");
    for (int i = 0; i < numVariables; i++) {
        printf("%s = %lf\n", variables[i].name, variables[i].value);
    }
}

void plotGraph(double xMin, double xMax, double yMin, double yMax, char* title) {
    printf("Plotting graph...\n");
    FILE* file = fopen("graph.dat", "w");
    fprintf(file, "set title \"%s\"\n", title);
    fprintf(file, "set xrange [%lf:%lf]\n", xMin, xMax);
    fprintf(file, "set yrange [%lf:%lf]\n", yMin, yMax);
    fprintf(file, "plot '-'\n");
    for (int i = 0; i < numVariables; i++) {
        fprintf(file, "%s %s\n", variables[i].name, variables[i].value);
    }
    fclose(file);
    system("gnuplot graph.dat");
}

int main() {
    addVariable("x", 0);
    addVariable("y", 0);
    addVariable("z", 0);

    variables[0].value = 1;
    variables[1].value = 2;
    variables[2].value = 3;

    printVariables();

    plotGraph(-5, 5, -5, 5, "Multivariable Graph");

    return 0;
}