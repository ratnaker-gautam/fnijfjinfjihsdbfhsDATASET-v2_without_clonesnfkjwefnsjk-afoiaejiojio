//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_OPERATIONS 10
#define MAX_EXPRESSION_LENGTH 100

typedef struct {
    char name[20];
    double (*function)(double, double);
} Operation;

double add(double a, double b) { return a + b; }
double subtract(double a, double b) { return a - b; }
double multiply(double a, double b) { return a * b; }
double divide(double a, double b) { return b != 0 ? a / b : NAN; }
double power(double a, double b) { return pow(a, b); }
double modulus(double a, double b) { return (int)a % (int)b; }
double square_root(double a, double b) { return sqrt(a); }
double logarithm(double a, double b) { return log(a); }
double sine(double a, double b) { return sin(a); }
double cosine(double a, double b) { return cos(a); }

void init_operations(Operation ops[]) {
    strcpy(ops[0].name, "Add");
    ops[0].function = add;

    strcpy(ops[1].name, "Subtract");
    ops[1].function = subtract;

    strcpy(ops[2].name, "Multiply");
    ops[2].function = multiply;

    strcpy(ops[3].name, "Divide");
    ops[3].function = divide;

    strcpy(ops[4].name, "Power");
    ops[4].function = power;

    strcpy(ops[5].name, "Modulus");
    ops[5].function = modulus;

    strcpy(ops[6].name, "Square Root");
    ops[6].function = square_root;

    strcpy(ops[7].name, "Logarithm");
    ops[7].function = logarithm;

    strcpy(ops[8].name, "Sine");
    ops[8].function = sine;

    strcpy(ops[9].name, "Cosine");
    ops[9].function = cosine;
}

void display_operations(Operation ops[], int count) {
    printf("Available Operations:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s\n", i + 1, ops[i].name);
    }
}

int main() {
    Operation operations[MAX_OPERATIONS];
    init_operations(operations);

    display_operations(operations, MAX_OPERATIONS);
    
    int choice;
    double num1, num2, result;

    while (1) {
        printf("Select an operation (1-%d) or 0 to exit: ", MAX_OPERATIONS);
        scanf("%d", &choice);

        if (choice == 0) {
            break;
        } else if (choice < 1 || choice > MAX_OPERATIONS) {
            printf("Invalid choice. Please try again.\n");
            continue;
        }

        printf("Enter first number: ");
        scanf("%lf", &num1);

        // If user selects square root, logarithm, sine, or cosine, we only require one input
        if (choice >= 7 && choice <= 9) {
            result = operations[choice - 1].function(num1, 0);
        } else {
            printf("Enter second number: ");
            scanf("%lf", &num2);
            result = operations[choice - 1].function(num1, num2);
        }

        if (isnan(result)) {
            printf("Error: Invalid operation (e.g., division by zero).\n");
        } else {
            printf("Result: %.2lf\n", result);
        }
        printf("\n");
    }

    printf("Exiting calculator. Goodbye!\n");
    return 0;
}