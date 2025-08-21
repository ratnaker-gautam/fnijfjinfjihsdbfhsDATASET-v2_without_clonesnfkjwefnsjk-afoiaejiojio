//GPT-4o-mini DATASET v1.0 Category: Prime Number Generator ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

void printPrimeNumbers(int limit);
bool isPrime(int number);
void handleInput(char *input);
void greetUser();
void displayMenu();

int main() {
    greetUser();
    char input[10];
    
    while (1) {
        displayMenu();
        printf("Enter the number to find prime numbers (or 'exit' to quit): ");
        handleInput(input);
        
        if (strcmp(input, "exit") == 0) {
            printf("Exiting program. Goodbye!\n");
            break;
        }
        
        int limit = atoi(input);
        if (limit < 2) {
            printf("Please enter a number greater than 1.\n");
        } else {
            printf("Prime numbers up to %d are:\n", limit);
            printPrimeNumbers(limit);
        }
    }

    return 0;
}

void greetUser() {
    printf("********************************************\n");
    printf("        Welcome to the Prime Number        \n");
    printf("                Generator Tool              \n");
    printf("********************************************\n");
}

void displayMenu() {
    printf("======== Prime Number Generator ===========\n");
    printf("1. Generate prime numbers\n");
    printf("2. Exit\n");
    printf("============================================\n");
}

void handleInput(char *input) {
    if (fgets(input, 10, stdin) != NULL) {
        size_t len = strlen(input);
        if (len > 0 && input[len-1] == '\n') {
            input[len-1] = '\0';
        }
    }
}

void printPrimeNumbers(int limit) {
    for (int number = 2; number <= limit; number++) {
        if (isPrime(number)) {
            printf("%d ", number);
        }
    }
    printf("\n");
}

bool isPrime(int number) {
    if (number <= 1) return false;
    if (number <= 3) return true;
    if (number % 2 == 0 || number % 3 == 0) return false;

    for (int i = 5; i * i <= number; i += 6) {
        if (number % i == 0 || number % (i + 2) == 0) {
            return false;
        }
    }
    return true;
}