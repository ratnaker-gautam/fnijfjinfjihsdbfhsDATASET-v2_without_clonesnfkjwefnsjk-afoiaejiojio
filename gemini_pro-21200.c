//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_HISTORY_SIZE 100

typedef struct {
    char *expression;
    double result;
} CalculationHistory;

CalculationHistory history[MAX_HISTORY_SIZE];
int history_index = 0;

void add_to_history(char *expression, double result) {
    history[history_index].expression = expression;
    history[history_index].result = result;
    history_index++;
}

double calculate(char *expression) {
    double result = 0;
    char *token = strtok(expression, " ");
    while (token != NULL) {
        if (!strcmp(token, "+")) {
            result += atof(strtok(NULL, " "));
        } else if (!strcmp(token, "-")) {
            result -= atof(strtok(NULL, " "));
        } else if (!strcmp(token, "*")) {
            result *= atof(strtok(NULL, " "));
        } else if (!strcmp(token, "/")) {
            result /= atof(strtok(NULL, " "));
        } else if (!strcmp(token, "sin")) {
            result = sin(atof(strtok(NULL, " ")));
        } else if (!strcmp(token, "cos")) {
            result = cos(atof(strtok(NULL, " ")));
        } else if (!strcmp(token, "tan")) {
            result = tan(atof(strtok(NULL, " ")));
        } else if (!strcmp(token, "pow")) {
            result = pow(atof(strtok(NULL, " ")), atof(strtok(NULL, " ")));
        } else if (!strcmp(token, "sqrt")) {
            result = sqrt(atof(strtok(NULL, " ")));
        }
        token = strtok(NULL, " ");
    }
    return result;
}

void print_history() {
    for (int i = 0; i < history_index; i++) {
        printf("%s = %f\n", history[i].expression, history[i].result);
    }
}

int main() {
    char input[1024];
    while (1) {
        printf("> ");
        fgets(input, 1024, stdin);
        if (!strcmp(input, "exit\n")) {
            break;
        } else if (!strcmp(input, "history\n")) {
            print_history();
        } else {
            double result = calculate(input);
            printf("= %f\n", result);
            add_to_history(input, result);
        }
    }
    return 0;
}