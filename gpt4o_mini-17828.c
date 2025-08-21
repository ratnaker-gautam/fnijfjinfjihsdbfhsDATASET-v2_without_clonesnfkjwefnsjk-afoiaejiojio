//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: Cryptic
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100
#define SEED_VAL 5

void display_options() {
    printf("Welcome to the Cryptic Math Exercise!\n");
    printf("Please choose an option:\n");
    printf("1. Calculate Square Root\n");
    printf("2. Calculate Power\n");
    printf("3. Generate Random Number\n");
    printf("4. Exit\n");
}

double calculate_square_root(double number) {
    if (number < 0) {
        printf("Error: Cannot compute square root of a negative number.\n");
        return -1.0;
    }
    return sqrt(number);
}

double calculate_power(double base, double exponent) {
    return pow(base, exponent);
}

int generate_random_number() {
    return rand() % MAX_NUM;
}

void clear_input_buffer() {
    while (getchar() != '\n');
}

int main() {
    int choice;
    double num1, num2, result;

    srand(time(NULL) + SEED_VAL);

    while (1) {
        display_options();
        printf("Your choice: ");
        scanf("%d", &choice);
        clear_input_buffer(); // Clear input buffer to avoid unwanted behavior

        switch (choice) {
            case 1:
                printf("You have chosen to calculate the square root.\n");
                printf("Enter a number: ");
                scanf("%lf", &num1);
                result = calculate_square_root(num1);
                if (result != -1.0) {
                    printf("The square root of %.2f is %.2f\n", num1, result);
                }
                break;
            case 2:
                printf("You have chosen to calculate power.\n");
                printf("Enter base: ");
                scanf("%lf", &num1);
                printf("Enter exponent: ");
                scanf("%lf", &num2);
                result = calculate_power(num1, num2);
                printf("%.2f raised to the power of %.2f is %.2f\n", num1, num2, result);
                break;
            case 3:
                printf("Generating a random number...\n");
                result = generate_random_number();
                printf("The random number generated is: %d\n", (int)result);
                break;
            case 4:
                printf("Exiting the program. Thank you!\n");
                return 0;
            default:
                printf("Invalid choice! Please select again.\n");
                break;
        }
        printf("\n");
    }
    return 0;
}