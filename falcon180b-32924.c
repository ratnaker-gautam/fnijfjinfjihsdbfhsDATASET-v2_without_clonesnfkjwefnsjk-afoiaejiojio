//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>

#define MAX_INPUT_LENGTH 100
#define MAX_OUTPUT_LENGTH 50

char input[MAX_INPUT_LENGTH];
char output[MAX_OUTPUT_LENGTH];

int main() {
    printf("Welcome to the Scientific Calculator!\n\n");

    while (1) {
        printf("Enter an expression: ");
        fgets(input, MAX_INPUT_LENGTH, stdin);

        int input_length = strlen(input);
        if (input_length == 1 && input[0] == 'q') {
            break;
        }

        char *token = strtok(input, " ");
        while (token!= NULL) {
            if (isalpha(token[0])) {
                printf("Error: Invalid input.\n");
                break;
            }

            double num = atof(token);
            if (isnan(num)) {
                printf("Error: Invalid input.\n");
                break;
            }

            if (token[0] == '-') {
                num = -num;
            }

            if (output[0] == '\0') {
                sprintf(output, "%lf", num);
            } else {
                char *op = strtok(output, " ");
                while (op!= NULL) {
                    if (op[0] == '+') {
                        strcat(output, " + ");
                    } else if (op[0] == '-') {
                        strcat(output, " - ");
                    } else if (op[0] == '*') {
                        strcat(output, " * ");
                    } else if (op[0] == '/') {
                        strcat(output, " / ");
                    }

                    op = strtok(NULL, " ");
                }
                strcat(output, token);
            }

            token = strtok(NULL, " ");
        }

        if (output[0]!= '\0') {
            printf("Result: %s\n", output);
        }
    }

    return 0;
}