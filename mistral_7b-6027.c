//MISTRAL-7B DATASET v1.0 Category: Basic Unix-like Shell ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <math.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_INPUT_SIZE 1024
#define PI 3.14159265358979323846

int main() {
    char input[MAX_INPUT_SIZE];
    int status;
    pid_t pid;

    while (1) {
        printf("Calculator Shell > ");
        fgets(input, MAX_INPUT_SIZE, stdin);
        input[strcspn(input, "\n")] = '\0';

        if (strcmp(input, "exit") == 0) {
            break;
        }

        char* token = strtok(input, " ");
        char* num1 = strtok(NULL, " ");
        char* num2 = strtok(NULL, " ");
        char* operator = strtok(NULL, " ");

        double result;

        if (num1 == NULL || num2 == NULL || operator == NULL) {
            printf("Invalid input\n");
            continue;
        }

        double num1_value = atof(num1);
        double num2_value = atof(num2);

        if (operator[0] == '+') {
            result = num1_value + num2_value;
        } else if (operator[0] == '-') {
            result = num1_value - num2_value;
        } else if (operator[0] == '*') {
            result = num1_value * num2_value;
        } else if (operator[0] == '/') {
            if (num2_value == 0) {
                printf("Error: Division by zero\n");
                continue;
            }
            result = num1_value / num2_value;
        } else if (operator[0] == '%') {
            result = fmod(num1_value, num2_value);
        } else if (operator[0] == 's') {
            result = sin(num1_value * PI / 180.0);
        } else if (operator[0] == 'c') {
            result = cos(num1_value * PI / 180.0);
        } else {
            printf("Invalid operator\n");
            continue;
        }

        pid = fork();

        if (pid < 0) {
            perror("Error: Fork failed");
            continue;
        } else if (pid > 0) {
            waitpid(pid, &status, 0);
            printf("%.2lf\n", result);
            continue;
        }

        printf("%.2lf %s %.2lf = ", num1_value, operator, num2_value);

        switch (operator[1]) {
            case '+':
                printf("%.2lf\n", result + getppid() * result);
                break;
            case '-':
                printf("%.2lf\n", result - getppid() * result);
                break;
            case '*':
                printf("%.2lf\n", result * getppid() * result);
                break;
            case '/':
                printf("%.2lf\n", result / getppid() * result);
                break;
            default:
                printf("%.2lf\n", result);
                break;
        }

        exit(0);
    }

    return 0;
}