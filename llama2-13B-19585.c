//LLAMA2-13B DATASET v1.0 Category: Game ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_INPUT_LENGTH 100
#define MAX_VARIABLES 5

typedef struct {
    char name[20];
    double value;
} variable_t;

variable_t variables[MAX_VARIABLES];
int num_variables = 0;

void clear_screen(void);
void print_menu(void);
void take_input(void);
void calculate(void);
void display_results(void);

int main(void) {
    clear_screen();
    print_menu();

    while (1) {
        take_input();
        calculate();
        display_results();
    }

    return 0;
}

void clear_screen(void) {
    system("cls");
    printf("\033[H\033[2J");
}

void print_menu(void) {
    printf("Welcome to the Calm Calculator\n");
    printf("====================================\n");
    printf("Choose an option:\n");
    printf(" 1. Add\n");
    printf(" 2. Subtract\n");
    printf(" 3. Multiply\n");
    printf(" 4. Divide\n");
    printf(" 5. Clear\n");
    printf(" 6. Quit\n");
}

void take_input(void) {
    int choice;

    printf("Enter your choice: ");
    scanf("%d", &choice);

    if (choice == 1) {
        printf("Enter two numbers to add: ");
        double num1, num2;
        scanf("%lf%lf", &num1, &num2);
        variables[num_variables].value = num1 + num2;
        num_variables++;
    } else if (choice == 2) {
        printf("Enter two numbers to subtract: ");
        double num1, num2;
        scanf("%lf%lf", &num1, &num2);
        variables[num_variables].value = num1 - num2;
        num_variables++;
    } else if (choice == 3) {
        printf("Enter two numbers to multiply: ");
        double num1, num2;
        scanf("%lf%lf", &num1, &num2);
        variables[num_variables].value = num1 * num2;
        num_variables++;
    } else if (choice == 4) {
        printf("Enter two numbers to divide: ");
        double num1, num2;
        scanf("%lf%lf", &num1, &num2);
        variables[num_variables].value = num1 / num2;
        num_variables++;
    } else if (choice == 5) {
        clear_variables();
    } else if (choice == 6) {
        exit(0);
    }
}

void calculate(void) {
    for (int i = 0; i < num_variables; i++) {
        double sum = 0;
        for (int j = 0; j < i; j++) {
            sum += variables[j].value;
        }
        variables[i].value = sum;
    }
}

void display_results(void) {
    for (int i = 0; i < num_variables; i++) {
        printf("%s: %f\n", variables[i].name, variables[i].value);
    }
}

void clear_variables(void) {
    for (int i = 0; i < num_variables; i++) {
        variables[i].value = 0;
    }
    num_variables = 0;
}