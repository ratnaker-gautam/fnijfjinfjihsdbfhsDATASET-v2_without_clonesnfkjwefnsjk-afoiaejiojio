//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_OPTIONS 10

void display_menu();
void calculate_area();
void calculate_factorial();
void calculate_fibonacci();
void calculate_prime_numbers();
void exit_program();

int main() {
    int choice;

    do {
        display_menu();
        printf("Enter your choice (1-%d): ", MAX_OPTIONS);
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                calculate_area();
                break;
            case 2:
                calculate_factorial();
                break;
            case 3:
                calculate_fibonacci();
                break;
            case 4:
                calculate_prime_numbers();
                break;
            case 5:
                printf("Exiting the program. Have a great day!\n");
                exit_program();
                break;
            default:
                printf("Invalid choice! Please select a valid option.\n");
                break;
        }

    } while (choice != 5);

    return 0;
}

void display_menu() {
    printf("\n--- Welcome to the Magical Math Adventure! ---\n");
    printf("1. Calculate the area of a circle\n");
    printf("2. Calculate factorial of a number\n");
    printf("3. Generate Fibonacci sequence\n");
    printf("4. Find prime numbers up to a given number\n");
    printf("5. Exit\n");
}

void calculate_area() {
    double radius, area;

    printf("Enter the radius of the circle: ");
    scanf("%lf", &radius);

    if (radius < 0) {
        printf("Invalid radius! Please enter a positive value.\n");
    } else {
        area = M_PI * pow(radius, 2);
        printf("The area of the circle with radius %.2lf is: %.2lf\n", radius, area);
    }
}

void calculate_factorial() {
    int num;
    unsigned long long factorial = 1;

    printf("Enter a number to calculate its factorial: ");
    scanf("%d", &num);

    if (num < 0) {
        printf("Factorial is not defined for negative numbers.\n");
    } else {
        for (int i = 1; i <= num; ++i) {
            factorial *= i;
        }
        printf("The factorial of %d is: %llu\n", num, factorial);
    }
}

void calculate_fibonacci() {
    int n;
    printf("Enter the number of terms in Fibonacci sequence: ");
    scanf("%d", &n);

    if (n <= 0) {
        printf("Please enter a positive integer.\n");
        return;
    }
    
    long long first = 0, second = 1, next;

    printf("Fibonacci Sequence: ");
    for (int i = 1; i <= n; ++i) {
        printf("%lld ", first);
        next = first + second;
        first = second;
        second = next;
    }
    printf("\n");
}

void calculate_prime_numbers() {
    int n;
    printf("Enter a number to find all prime numbers up to that number: ");
    scanf("%d", &n);

    if (n < 2) {
        printf("There are no prime numbers less than 2.\n");
        return;
    }

    printf("Prime numbers up to %d are: ", n);
    for (int num = 2; num <= n; num++) {
        int is_prime = 1;
        for (int i = 2; i <= sqrt(num); i++) {
            if (num % i == 0) {
                is_prime = 0;
                break;
            }
        }
        if (is_prime) {
            printf("%d ", num);
        }
    }
    printf("\n");
}

void exit_program() {
    printf("Thank you for playing the Magical Math Adventure!\n");
    printf("May your day be filled with numbers and magic!\n");
    exit(0);
}