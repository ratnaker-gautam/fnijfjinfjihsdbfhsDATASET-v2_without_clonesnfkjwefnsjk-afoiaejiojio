//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <math.h>

#define MAX_INPUT 100
#define MAX_RESULT 100

int main() {
    char input[MAX_INPUT];
    char result[MAX_RESULT];
    int i = 0;
    int j = 0;

    while (1) {
        printf("Enter an expression: ");
        fgets(input, MAX_INPUT, stdin);
        input[strcspn(input, "\n")] = '\0';

        if (strcmp(input, "exit") == 0) {
            break;
        }

        for (i = 0; i < strlen(input); i++) {
            if (isdigit(input[i])) {
                result[j++] = input[i];
            } else if (isalpha(input[i])) {
                switch (input[i]) {
                    case's':
                        result[j++] ='s';
                        break;
                    case 'c':
                        result[j++] = 'c';
                        break;
                    case 't':
                        result[j++] = 't';
                        break;
                    case 'h':
                        result[j++] = 'h';
                        break;
                    case 'p':
                        result[j++] = 'p';
                        break;
                    case 'l':
                        result[j++] = 'l';
                        break;
                    case 'a':
                        result[j++] = 'a';
                        break;
                    case 'g':
                        result[j++] = 'g';
                        break;
                    case 'e':
                        result[j++] = 'e';
                        break;
                    default:
                        break;
                }
            } else if (input[i] == '+' || input[i] == '-' || input[i] == '*' || input[i] == '/' || input[i] == '^' || input[i] == '(' || input[i] == ')') {
                result[j++] = input[i];
            }
        }

        result[j] = '\0';

        printf("Result: %s\n", result);
    }

    return 0;
}