//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define MAX_LENGTH 1000
#define MAX_HISTORY 10

typedef struct {
    char* expression;
    double result;
    time_t timestamp;
} History;

int history_count = 0;
History history[MAX_HISTORY];

double calculate(char* expression) {
    double result = 0;
    char* endptr = NULL;
    char* current_token = strtok(expression, " ");

    while (current_token!= NULL) {
        if (isdigit(current_token[0])) {
            result += atoi(current_token);
        } else {
            switch (current_token[0]) {
                case '+':
                    result += atoi(strtok(NULL, " "));
                    break;
                case '-':
                    result -= atoi(strtok(NULL, " "));
                    break;
                case '*':
                    result *= atoi(strtok(NULL, " "));
                    break;
                case '/':
                    result /= atoi(strtok(NULL, " "));
                    break;
                case '^':
                    result = pow(result, atoi(strtok(NULL, " ")));
                    break;
                case's':
                    srand(time(0));
                    result = rand() % atoi(strtok(NULL, " "));
                    break;
                case 'c':
                    result = sqrt(result);
                    break;
            }
        }
        current_token = strtok(NULL, " ");
    }

    return result;
}

void add_to_history(char* expression, double result) {
    if (history_count >= MAX_HISTORY) {
        history_count = 0;
    }

    history[history_count].expression = strdup(expression);
    history[history_count].result = result;
    history[history_count].timestamp = time(0);

    history_count++;
}

void print_history() {
    printf("History:\n");
    for (int i = 0; i < history_count; i++) {
        printf("%d. %s = %.2f (%s)\n", i + 1, history[i].expression, history[i].result, ctime(&history[i].timestamp));
    }
}

int main() {
    char input[MAX_LENGTH];
    double result;

    printf("Welcome to the Scientific Calculator!\n");
    while (1) {
        printf("Enter an expression: ");
        fgets(input, MAX_LENGTH, stdin);
        result = calculate(input);
        printf("Result: %.2f\n", result);
        add_to_history(input, result);
        print_history();
    }

    return 0;
}