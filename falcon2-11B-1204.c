//Falcon2-11B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: standalone
#include <stdio.h>
#include <math.h>

// Function to get the next number
int getNextNum() {
    char c = getchar();
    if (c == '0')
        c = getchar();
    return c - '0';
}

// Function to get the current number
int getCurNum() {
    char c = getchar();
    if (c == '0')
        c = getchar();
    return c - '0';
}

// Function to clear the display
void clearDisplay() {
    printf("\n");
}

// Function to display the current number
void displayNum(int num) {
    printf("%d", num);
}

// Function to display the operator
void displayOp(char op) {
    printf("%c", op);
}

// Function to evaluate the expression
int evaluateExpr(char op, int num1, int num2) {
    if (op == '+')
        return num1 + num2;
    else if (op == '-')
        return num1 - num2;
    else if (op == '*')
        return num1 * num2;
    else if (op == '/')
        return num1 / num2;
    else if (op == '^')
        return pow(num1, num2);
    else if (op == '=') {
        int result = evaluateExpr(getNextNum(), num1, num2);
        printf("= %d\n", result);
        return result;
    }
    else
        return 0;
}

int main() {
    int num1, num2;
    char op;

    while (1) {
        printf("Enter the expression: ");
        num1 = getCurNum();
        op = getNextNum();
        num2 = getCurNum();

        clearDisplay();
        displayNum(num1);
        displayOp(op);
        displayNum(num2);
        int result = evaluateExpr(op, num1, num2);
        displayNum(result);
        printf("\n");
    }

    return 0;
}