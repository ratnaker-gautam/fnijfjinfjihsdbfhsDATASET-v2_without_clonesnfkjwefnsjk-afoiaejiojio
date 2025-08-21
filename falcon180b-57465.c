//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>

int main() {
    char input[1000]; // buffer to store user input
    char *token; // pointer to tokenize input
    int i, j, k; // loop variables
    double num1, num2, result; // variables to store numbers and result
    int choice; // variable to store user's choice from menu
    bool done = false; // flag to exit loop

    // print welcome message
    printf("Welcome to the Scientific Calculator!\n");

    // main loop
    while (!done) {
        // clear input buffer
        memset(input, 0, sizeof(input));

        // get user input
        printf("Enter your calculation: ");
        fgets(input, sizeof(input), stdin);

        // tokenize input
        token = strtok(input, " ");
        while (token!= NULL) {
            // convert string to number
            num1 = atof(token);

            // perform calculation based on operator
            switch (*token) {
                case '+':
                    num2 = atof(strtok(NULL, " "));
                    result = num1 + num2;
                    break;
                case '-':
                    num2 = atof(strtok(NULL, " "));
                    result = num1 - num2;
                    break;
                case '*':
                    num2 = atof(strtok(NULL, " "));
                    result = num1 * num2;
                    break;
                case '/':
                    num2 = atof(strtok(NULL, " "));
                    if (num2 == 0) {
                        printf("Error: Division by zero.\n");
                    } else {
                        result = num1 / num2;
                    }
                    break;
                case '^':
                    num2 = atof(strtok(NULL, " "));
                    result = pow(num1, num2);
                    break;
                case's':
                    srand(time(NULL));
                    num2 = rand() % 100 + 1;
                    result = num1 + num2;
                    break;
                case 'c':
                    printf("Clearing input buffer...\n");
                    memset(input, 0, sizeof(input));
                    break;
                case 'q':
                    done = true;
                    break;
                default:
                    printf("Invalid operator.\n");
            }

            // print result
            printf("Result: %.2f\n", result);

            // get next token
            token = strtok(NULL, " ");
        }
    }

    return 0;
}