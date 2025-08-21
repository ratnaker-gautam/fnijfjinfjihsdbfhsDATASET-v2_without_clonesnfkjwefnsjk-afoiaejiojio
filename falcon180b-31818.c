//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_LEN 1000

char input[MAX_LEN];
int pos = 0;

void clear() {
    pos = 0;
    strcpy(input, "");
}

void backspace() {
    if (pos > 0) {
        input[pos - 1] = '\0';
        pos--;
    }
}

void append(char c) {
    if (pos < MAX_LEN - 1) {
        input[pos++] = c;
        input[pos] = '\0';
    }
}

int is_number(char c) {
    return (c >= '0' && c <= '9');
}

int is_operator(char c) {
    return (c == '+' || c == '-' || c == '*' || c == '/' || c == '^');
}

int is_function(char c) {
    return (c =='s' || c == 'c' || c == 't' || c == 'l' || c == 'a');
}

double evaluate() {
    char *token = strtok(input, " ");
    double result = atof(token);
    while ((token = strtok(NULL, " "))!= NULL) {
        if (is_operator(*token)) {
            switch (*token) {
                case '+':
                    result += atof(token + 1);
                    break;
                case '-':
                    result -= atof(token + 1);
                    break;
                case '*':
                    result *= atof(token + 1);
                    break;
                case '/':
                    result /= atof(token + 1);
                    break;
                case '^':
                    result = pow(result, atof(token + 1));
                    break;
            }
        } else if (is_function(*token)) {
            switch (*token) {
                case's':
                    result = sin(result);
                    break;
                case 'c':
                    result = cos(result);
                    break;
                case 't':
                    result = tan(result);
                    break;
                case 'l':
                    result = log(result);
                    break;
                case 'a':
                    result = atan(result);
                    break;
            }
        }
    }
    return result;
}

int main() {
    printf("Enter a mathematical expression:\n");
    fgets(input, MAX_LEN, stdin);
    clear();
    double result = evaluate();
    printf("Result: %f\n", result);
    return 0;
}