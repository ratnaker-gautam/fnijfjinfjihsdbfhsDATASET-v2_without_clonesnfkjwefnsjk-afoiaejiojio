//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>
#include <string.h>

#define MAX_LINE 1000
#define MAX_HISTORY 100

char input_buffer[MAX_LINE];
char *token;
char history[MAX_HISTORY][MAX_LINE];
int history_index = 0;

void add_history(char *line) {
    strcpy(history[history_index], line);
    history_index = (history_index + 1) % MAX_HISTORY;
}

void print_history() {
    for (int i = 0; i < MAX_HISTORY; i++) {
        if (history[i][0]!= '\0') {
            printf("%d: %s\n", i + 1, history[i]);
        }
    }
}

double evaluate_expression(char *expr) {
    double result = 0;
    int i = 0;
    while (isspace(expr[i])) {
        i++;
    }
    while (expr[i]!= '\0') {
        if (isdigit(expr[i])) {
            result = result * 10 + (expr[i] - '0');
        } else if (expr[i] == '+' || expr[i] == '-' || expr[i] == '*' || expr[i] == '/') {
            result = result + atoi(input_buffer);
            strcpy(input_buffer, "");
        }
        i++;
    }
    return result;
}

int main() {
    printf("Welcome to the Scientific Calculator!\n");
    while (1) {
        printf("Enter an expression: ");
        fgets(input_buffer, MAX_LINE, stdin);
        token = strtok(input_buffer, " ");
        while (token!= NULL) {
            if (isalpha(token[0]) || isdigit(token[0])) {
                printf("%s ", token);
                if (isdigit(token[0])) {
                    add_history(input_buffer);
                }
            } else if (token[0] == '=') {
                double result = evaluate_expression(input_buffer);
                printf("%g\n", result);
                add_history(input_buffer);
            } else if (strcmp(token, "clear") == 0) {
                memset(input_buffer, '\0', MAX_LINE);
            } else if (strcmp(token, "history") == 0) {
                print_history();
            }
            token = strtok(NULL, " ");
        }
    }
    return 0;
}