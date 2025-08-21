//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>

#define MAX_LEN 100
#define MAX_HISTORY 10

char input[MAX_LEN];
char history[MAX_HISTORY][MAX_LEN];
int history_index = 0;

void push_history(char* str) {
    if (history_index >= MAX_HISTORY) {
        history_index = 0;
    }
    strcpy(history[history_index], str);
    history_index++;
}

void print_history() {
    int i;
    for (i = 0; i < MAX_HISTORY; i++) {
        if (history[i][0]!= '\0') {
            printf("%s\n", history[i]);
        }
    }
}

int main() {
    char c;
    int i, j, k, len, num_history = 0;
    double num1, num2, result;
    char* token;

    printf("Welcome to the Scientific Calculator!\n");
    while (1) {
        printf("Enter an expression: ");
        fgets(input, MAX_LEN, stdin);
        len = strlen(input);
        if (len == 0 || input[0] == '\n') {
            continue;
        }
        push_history(input);

        token = strtok(input, " ");
        while (token!= NULL) {
            if (isdigit(token[0])) {
                num1 = atof(token);
            } else if (isalpha(token[0])) {
                switch (token[0]) {
                    case's':
                        printf("sin(%g) = %g\n", num1, sin(num1));
                        break;
                    case 'c':
                        printf("cos(%g) = %g\n", num1, cos(num1));
                        break;
                    case 't':
                        printf("tan(%g) = %g\n", num1, tan(num1));
                        break;
                    case 'l':
                        printf("log(%g) = %g\n", num1, log(num1));
                        break;
                    case 'e':
                        printf("exp(%g) = %g\n", num1, exp(num1));
                        break;
                    default:
                        printf("Invalid function: %s\n", token);
                }
            } else if (token[0] == '(' || token[0] == ')' || token[0] == '+' || token[0] == '-' || token[0] == '*' || token[0] == '/') {
                printf("Invalid character: %c\n", token[0]);
            }
            token = strtok(NULL, " ");
        }
        printf("\n");
    }

    return 0;
}