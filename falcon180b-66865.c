//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_INPUT_SIZE 100
#define MAX_OUTPUT_SIZE 100
#define NUM_FUNCTIONS 10

char *functions[NUM_FUNCTIONS] = {"sin", "cos", "tan", "log", "ln", "sqrt", "abs", "exp", "floor", "ceil"};

void print_menu() {
    printf("Select a function:\n");
    for (int i = 0; i < NUM_FUNCTIONS; i++) {
        printf("%d. %s\n", i+1, functions[i]);
    }
}

int main() {
    char input[MAX_INPUT_SIZE];
    char *token;
    int choice;

    printf("Enter an expression: ");
    fgets(input, MAX_INPUT_SIZE, stdin);

    token = strtok(input, " ");

    while (token!= NULL) {
        if (strcmp(token, "+") == 0 || strcmp(token, "-") == 0 || strcmp(token, "*") == 0 || strcmp(token, "/") == 0) {
            printf("%s ", token);
        } else {
            choice = -1;
            print_menu();
            scanf("%d", &choice);
            switch (choice) {
                case 1:
                    printf("sin(%s)\n", token);
                    break;
                case 2:
                    printf("cos(%s)\n", token);
                    break;
                case 3:
                    printf("tan(%s)\n", token);
                    break;
                case 4:
                    printf("log(%s)\n", token);
                    break;
                case 5:
                    printf("ln(%s)\n", token);
                    break;
                case 6:
                    printf("sqrt(%s)\n", token);
                    break;
                case 7:
                    printf("abs(%s)\n", token);
                    break;
                case 8:
                    printf("exp(%s)\n", token);
                    break;
                case 9:
                    printf("floor(%s)\n", token);
                    break;
                case 10:
                    printf("ceil(%s)\n", token);
                    break;
                default:
                    printf("Invalid function\n");
            }
        }
        token = strtok(NULL, " ");
    }

    return 0;
}