//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_HISTORY 10
#define MAX_NUM_DIGITS 100

typedef struct {
    char *expression;
    double result;
} history_entry;

history_entry history[MAX_HISTORY];
int history_index = 0;

void push_history(char *expression, double result) {
    history[history_index].expression = strdup(expression);
    history[history_index].result = result;
    history_index = (history_index + 1) % MAX_HISTORY;
}

void print_history() {
    for (int i = 0; i < MAX_HISTORY; i++) {
        if (history[i].expression == NULL) {
            continue;
        }
        printf("%d: %s = %f\n", i, history[i].expression, history[i].result);
    }
}

double evaluate(char *expression) {
    char *token = strtok(expression, " ");
    double result = 0;

    while (token != NULL) {
        if (*token == '+') {
            result += strtod(strtok(NULL, " "), NULL);
        } else if (*token == '-') {
            result -= strtod(strtok(NULL, " "), NULL);
        } else if (*token == '*') {
            result *= strtod(strtok(NULL, " "), NULL);
        } else if (*token == '/') {
            result /= strtod(strtok(NULL, " "), NULL);
        } else if (*token == '^') {
            result = pow(result, strtod(strtok(NULL, " "), NULL));
        } else {
            result = strtod(token, NULL);
        }
        token = strtok(NULL, " ");
    }

    return result;
}

int main() {
    char input[MAX_NUM_DIGITS];
    double result;

    while (1) {
        printf("> ");
        fgets(input, MAX_NUM_DIGITS, stdin);

        if (strcmp(input, "exit\n") == 0) {
            break;
        } else if (strcmp(input, "history\n") == 0) {
            print_history();
        } else {
            result = evaluate(input);
            printf("= %f\n", result);
            push_history(input, result);
        }
    }

    return 0;
}