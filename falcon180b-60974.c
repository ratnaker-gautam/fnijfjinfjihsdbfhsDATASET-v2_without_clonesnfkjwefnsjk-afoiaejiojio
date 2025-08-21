//Falcon-180B DATASET v1.0 Category: User Input Sanitizer ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 100
#define MAX_NUM_VARIABLES 10

int num_variables = 0;
char variable_names[MAX_NUM_VARIABLES][20];
char variable_values[MAX_NUM_VARIABLES][MAX_INPUT_SIZE];

void add_variable(char* name, char* value) {
    if (num_variables >= MAX_NUM_VARIABLES) {
        printf("Error: Maximum number of variables reached.\n");
        exit(1);
    }
    strcpy(variable_names[num_variables], name);
    strcpy(variable_values[num_variables], value);
    num_variables++;
}

void print_variables() {
    printf("Variables:\n");
    for (int i = 0; i < num_variables; i++) {
        printf("%s: %s\n", variable_names[i], variable_values[i]);
    }
}

int main() {
    char input[MAX_INPUT_SIZE];
    char* token;
    char* name;
    char* value;

    printf("Enter variables (name=value):\n");
    fgets(input, MAX_INPUT_SIZE, stdin);

    token = strtok(input, " ");
    while (token!= NULL) {
        name = strtok(token, "=");
        value = strtok(NULL, " ");
        if (name == NULL || value == NULL) {
            printf("Error: Invalid variable format.\n");
            exit(1);
        }
        add_variable(name, value);
        token = strtok(NULL, " ");
    }

    printf("Variables:\n");
    print_variables();

    return 0;
}