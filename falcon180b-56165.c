//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CONSPIRACIES 100
#define MAX_VARIABLES 10
#define MAX_VALUES 100

typedef struct {
    char name[20];
    char value[50];
} Variable;

Variable variables[MAX_VARIABLES];
char conspiracies[MAX_CONSPIRACIES][200];
int numConspiracies = 0;
int numVariables = 0;

void generateVariable() {
    variables[numVariables].name[0] = '\0';
    variables[numVariables].value[0] = '\0';

    int nameLength = rand() % 10 + 5;
    for (int i = 0; i < nameLength; i++) {
        variables[numVariables].name[i] = rand() % 26 + 'a';
    }

    int valueLength = rand() % 50 + 1;
    for (int i = 0; i < valueLength; i++) {
        variables[numVariables].value[i] = rand() % 26 + 'a';
    }

    numVariables++;
}

void generateConspiracy() {
    int numVariablesInConspiracy = rand() % MAX_VARIABLES + 1;
    int variablesInConspiracy[numVariablesInConspiracy];

    for (int i = 0; i < numVariablesInConspiracy; i++) {
        variablesInConspiracy[i] = rand() % numVariables;
    }

    char conspiracy[200];
    conspiracy[0] = '\0';

    for (int i = 0; i < numVariablesInConspiracy; i++) {
        strcat(conspiracy, variables[variablesInConspiracy[i]].name);
        strcat(conspiracy, ", ");
    }

    conspiracy[strlen(conspiracy) - 2] = '\0';
    strcat(conspiracy, " is a lie perpetuated by ");

    for (int i = 0; i < numVariablesInConspiracy; i++) {
        strcat(conspiracy, variables[variablesInConspiracy[i]].value);
        strcat(conspiracy, ", ");
    }

    conspiracy[strlen(conspiracy) - 2] = '\0';

    strcpy(conspiracies[numConspiracies], conspiracy);
    numConspiracies++;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_VARIABLES; i++) {
        generateVariable();
    }

    for (int i = 0; i < MAX_CONSPIRACIES; i++) {
        generateConspiracy();
    }

    printf("Random Conspiracy Theories:\n");
    for (int i = 0; i < numConspiracies; i++) {
        printf("%s\n", conspiracies[i]);
    }

    return 0;
}