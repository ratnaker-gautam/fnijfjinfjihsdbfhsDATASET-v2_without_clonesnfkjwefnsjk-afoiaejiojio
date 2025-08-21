//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define RESET "\033[0m"
#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define BLUE "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN "\033[36m"
#define WHITE "\033[37m"

int main() {
    printf("%s", CYAN);
    printf("╔════════════════════════════════════════════════════════════════════╗\n");
    printf("║                                                                        ║\n");
    printf("║             ███    ███ ███████ ██   ██ ██ ███████               ║\n");
    printf("║            ████  ████ ██    ██ ██  ██ ██ ██    ██              ║\n");
    printf("║           ██ ████ ██ █████ ██ ██ ██ ██ ███████               ║\n");
    printf("║           ██  ██ ██ ██    ██ ██ ██ ██ ██    ██               ║\n");
    printf("║           ██  ██ ██ ███████ ██  ██ ██ ███████               ║\n");
    printf("║                                                                        ║\n");
    printf("╚════════════════════════════════════════════════════════════════════╝\n\n%s", RESET);

    double num1, num2;
    char op;
    int choice;

    do {
        printf("%s", GREEN);
        printf("╔════════════════════════════════╗\n");
        printf("║                                ║\n");
        printf("║  1. Basic Arithmetic Operations  ║\n");
        printf("║  2. Trigonometric Functions     ║\n");
        printf("║  3. Logarithmic Functions      ║\n");
        printf("║  4. Power and Root Functions    ║\n");
        printf("║  5. Exit                        ║\n");
        printf("║                                ║\n");
        printf("╚════════════════════════════════╝\n\n%s", RESET);

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                printf("Enter the operator (+, -, *, /): ");
                scanf(" %c", &op);

                switch (op) {
                    case '+':
                        printf("Result: %.2lf\n", num1 + num2);
                        break;
                    case '-':
                        printf("Result: %.2lf\n", num1 - num2);
                        break;
                    case '*':
                        printf("Result: %.2lf\n", num1 * num2);
                        break;
                    case '/':
                        if (num2 == 0) {
                            printf("Error: Division by zero\n");
                        } else {
                            printf("Result: %.2lf\n", num1 / num2);
                        }
                        break;
                    default:
                        printf("Invalid operator\n");
                }
                break;
            case 2:
                printf("Enter an angle in degrees: ");
                scanf("%lf", &num1);
                printf("Enter the function (sin, cos, tan): ");
                scanf(" %c", &op);

                switch (op) {
                    case 's':
                        printf("Result: %.2lf\n", sin(num1 * M_PI / 180));
                        break;
                    case 'c':
                        printf("Result: %.2lf\n", cos(num1 * M_PI / 180));
                        break;
                    case 't':
                        printf("Result: %.2lf\n", tan(num1 * M_PI / 180));
                        break;
                    default:
                        printf("Invalid function\n");
                }
                break;
            case 3:
                printf("Enter a number: ");
                scanf("%lf", &num1);
                printf("Enter the function (log, ln): ");
                scanf(" %c", &op);

                switch (op) {
                    case 'l':
                        printf("Result: %.2lf\n", log10(num1));
                        break;
                    case 'n':
                        printf("Result: %.2lf\n", log(num1));
                        break;
                    default:
                        printf("Invalid function\n");
                }
                break;
            case 4:
                printf("Enter a number: ");
                scanf("%lf", &num1);
                printf("Enter the power: ");
                scanf("%lf", &num2);
                printf("Result: %.2lf\n", pow(num1, num2));
                break;
            case 5:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice\n");
        }
    } while (choice != 5);

    return 0;
}