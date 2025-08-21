//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>

#define MAX_LEN 100

char input[MAX_LEN];
int pos = 0;

void clearInput() {
    pos = 0;
    input[0] = '\0';
}

void appendChar(char c) {
    if (pos < MAX_LEN - 1) {
        input[pos++] = c;
        input[pos] = '\0';
    }
}

void deleteChar() {
    if (pos > 0) {
        input[--pos] = '\0';
    }
}

void clearOutput() {
    printf("\n");
}

void printInput() {
    printf("%s", input);
}

int isValidInput() {
    char *ptr = input;
    while (*ptr) {
        if (!isdigit(*ptr) && *ptr!= '.' && *ptr!= '-') {
            return 0;
        }
        ptr++;
    }
    return 1;
}

int evaluateInput() {
    char *ptr = input;
    double result = 0.0;
    int sign = 1;
    while (*ptr) {
        if (*ptr == '-') {
            sign = -1;
            ptr++;
        } else if (*ptr == '.') {
            ptr++;
        } else if (*ptr >= '0' && *ptr <= '9') {
            result = result * 10.0 + (*ptr - '0');
            ptr++;
        } else {
            return 0;
        }
    }
    return sign * result;
}

int main() {
    clearInput();
    clearOutput();
    while (1) {
        printInput();
        printf("> ");
        fgets(input, MAX_LEN, stdin);
        if (strcmp(input, "exit\n") == 0) {
            break;
        }
        if (isValidInput()) {
            double result = evaluateInput();
            printf("Result: %lf\n", result);
        } else {
            printf("Invalid input\n");
        }
        clearInput();
    }
    return 0;
}