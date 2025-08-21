//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

char input[MAX_LENGTH];
int pos = 0;

void clear() {
    pos = 0;
    strcpy(input, "");
}

void backspace() {
    if (pos > 0) {
        pos--;
        input[pos] = '\0';
    }
}

void append(char c) {
    if (pos < MAX_LENGTH - 1) {
        input[pos++] = c;
        input[pos] = '\0';
    }
}

int is_valid_operator(char c) {
    switch (c) {
        case '+':
        case '-':
        case '*':
        case '/':
            return 1;
        default:
            return 0;
    }
}

int is_valid_number(char c) {
    if (isdigit(c)) {
        return 1;
    } else if (c == '.') {
        return 1;
    } else {
        return 0;
    }
}

int is_valid_input() {
    int i;
    for (i = 0; i < pos; i++) {
        if (!is_valid_number(input[i]) &&!is_valid_operator(input[i])) {
            return 0;
        }
    }
    return 1;
}

void evaluate() {
    int i;
    char *token;
    double num1, num2, result = 0;

    token = strtok(input, " ");
    while (token!= NULL) {
        if (is_valid_number(token[0])) {
            num1 = atof(token);
            result += num1;
        } else if (is_valid_operator(token[0])) {
            switch (token[0]) {
                case '+':
                    result += atof(strtok(NULL, " "));
                    break;
                case '-':
                    result -= atof(strtok(NULL, " "));
                    break;
                case '*':
                    result *= atof(strtok(NULL, " "));
                    break;
                case '/':
                    result /= atof(strtok(NULL, " "));
                    break;
            }
        }
        token = strtok(NULL, " ");
    }

    printf("%.2f\n", result);
    clear();
}

int main() {
    char c;
    while (1) {
        c = getchar();
        if (c == '\n') {
            evaluate();
        } else if (c == '\b') {
            backspace();
        } else if (isprint(c)) {
            append(c);
        }
    }
    return 0;
}