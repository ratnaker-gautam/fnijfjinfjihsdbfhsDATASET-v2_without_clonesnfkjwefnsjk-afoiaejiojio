//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <stdbool.h>
#include <unistd.h>

#define MAX_INPUT_LENGTH 100
#define MAX_OUTPUT_LENGTH 100
#define MAX_HISTORY_LENGTH 10

struct input_history {
    char input[MAX_INPUT_LENGTH];
    double result;
};

struct input_history history[MAX_HISTORY_LENGTH];
int history_index = 0;

void add_history(char* input, double result) {
    strcpy(history[history_index].input, input);
    history[history_index].result = result;
    history_index++;
    if (history_index >= MAX_HISTORY_LENGTH) {
        history_index = 0;
    }
}

void display_history() {
    printf("History:\n");
    for (int i = 0; i < MAX_HISTORY_LENGTH; i++) {
        if (history[i].input[0]!= '\0') {
            printf("%d. %s = %f\n", i+1, history[i].input, history[i].result);
        }
    }
}

double evaluate_expression(char* input) {
    double result = 0;
    char* token = strtok(input, " ");
    while (token!= NULL) {
        if (strcmp(token, "+") == 0) {
            result += evaluate_expression(strtok(NULL, " "));
        } else if (strcmp(token, "-") == 0) {
            result -= evaluate_expression(strtok(NULL, " "));
        } else if (strcmp(token, "*") == 0) {
            result *= evaluate_expression(strtok(NULL, " "));
        } else if (strcmp(token, "/") == 0) {
            result /= evaluate_expression(strtok(NULL, " "));
        } else if (isdigit(token[0])) {
            result = atof(token);
        }
        token = strtok(NULL, " ");
    }
    return result;
}

int main() {
    char input[MAX_INPUT_LENGTH];
    printf("Enter an expression: ");
    fgets(input, MAX_INPUT_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0';
    double result = evaluate_expression(input);
    printf("Result: %f\n", result);
    add_history(input, result);
    display_history();
    return 0;
}