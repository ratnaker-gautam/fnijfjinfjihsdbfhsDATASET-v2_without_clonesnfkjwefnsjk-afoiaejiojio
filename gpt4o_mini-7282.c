//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_LENGTH 100

// Function prototypes
void printMenu();
int readInteger();
void processNumber(int num);
void applyTransformations(int *num);
void displayResults(int original, int transformed);

int main() {
    int choice;
    int number;

    printf("Welcome to the Mind Bender Machine!\n");
    
    while (1) {
        printMenu();
        choice = readInteger();
        
        if (choice == 0) {
            printf("Thank you for using the Mind Bender Machine! Exiting...\n");
            break;
        } else if (choice == 1) {
            printf("Enter a number to transform: ");
            number = readInteger();
            processNumber(number);
        } else {
            printf("Invalid choice, please try again!\n");
        }
    }
    
    return 0;
}

void printMenu() {
    printf("\n--- Mind Bender Machine Menu ---\n");
    printf("1. Transform a Number\n");
    printf("0. Exit\n");
    printf("-------------------------------\n");
    printf("Choose an option: ");
}

int readInteger() {
    int num;
    while (scanf("%d", &num) != 1) {
        printf("That's not a valid number! Please try again: ");
        while (getchar() != '\n'); // Clear invalid input
    }
    while(getchar() != '\n'); // Clear the buffer
    return num;
}

void processNumber(int num) {
    printf("\nYou have chosen the number: %d\n", num);
    applyTransformations(&num);
    displayResults(num, (int)(pow(num, 1.5)));
}

void applyTransformations(int *num) {
    // First Transformation: Squaring the number
    *num = *num * *num;
    printf("After squaring: %d\n", *num);
    
    // Second Transformation: Adding a surprising twist
    *num += 42;
    printf("After adding 42: %d\n", *num);
    
    // Third Transformation: Taking the square root (if positive)
    if (*num >= 0) {
        *num = (int)sqrt(*num);
        printf("After square rooting (if non-negative): %d\n", *num);
    } else {
        printf("Cannot take square root of a negative number, moving on!\n");
    }
    
    // Fourth Transformation: A mind-bending twist
    *num = *num % 37; // Modulo to keep it interesting
    printf("After modulo 37: %d\n", *num);
}

void displayResults(int original, int transformed) {
    printf("\n--- Final Results ---\n");
    printf("Original Number: %d\n", original);
    printf("Transformed Number: %d\n", transformed);
    printf("Did you feel your mind bending?\n");
}