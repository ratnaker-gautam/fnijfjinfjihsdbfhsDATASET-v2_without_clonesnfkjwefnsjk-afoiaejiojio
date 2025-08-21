//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_NUMBERS 100
#define MAX_OPERATIONS 1000

int main() {
    int num_operations = 0;
    int num_numbers = 0;
    double numbers[MAX_NUMBERS];
    double results[MAX_NUMBERS];
    char operations[MAX_OPERATIONS];
    int i, j, k;

    srand(time(NULL));

    while (num_operations < MAX_OPERATIONS) {
        operations[num_operations] = rand() % 4;
        num_operations++;
    }

    for (i = 0; i < num_operations; i++) {
        switch (operations[i]) {
            case 0:
                printf("Enter a number: ");
                scanf("%lf", &numbers[num_numbers]);
                num_numbers++;
                break;
            case 1:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &numbers[num_numbers], &numbers[num_numbers + 1]);
                num_numbers += 2;
                break;
            case 2:
                printf("Enter an operation (+, -, *, /): ");
                scanf(" %c", &operations[i]);
                break;
            case 3:
                break;
            default:
                printf("Invalid operation.\n");
                exit(1);
        }
    }

    for (i = 0; i < num_operations; i++) {
        switch (operations[i]) {
            case 0:
                printf("%.2lf\n", numbers[num_numbers - 1]);
                break;
            case 1:
                results[num_numbers - 2] = numbers[num_numbers - 1];
                num_numbers--;
                break;
            case 2:
                switch (operations[i - 1]) {
                    case 0:
                        results[num_numbers - 2] = numbers[num_numbers - 1] + numbers[num_numbers - 2];
                        break;
                    case 1:
                        results[num_numbers - 2] = numbers[num_numbers - 1] - numbers[num_numbers - 2];
                        break;
                    case 2:
                        results[num_numbers - 2] = numbers[num_numbers - 1] * numbers[num_numbers - 2];
                        break;
                    case 3:
                        if (numbers[num_numbers - 1] == 0) {
                            printf("Division by zero.\n");
                            exit(1);
                        }
                        results[num_numbers - 2] = numbers[num_numbers - 1] / numbers[num_numbers - 2];
                        break;
                    default:
                        printf("Invalid operation.\n");
                        exit(1);
                }
                num_numbers--;
                break;
            case 3:
                printf("%.2lf\n", results[i]);
                break;
            default:
                printf("Invalid operation.\n");
                exit(1);
        }
    }

    return 0;
}