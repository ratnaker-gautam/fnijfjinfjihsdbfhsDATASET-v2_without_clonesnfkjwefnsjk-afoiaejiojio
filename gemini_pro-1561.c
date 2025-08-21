//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    // Let's dive into the world of numbers!

    // Declare our numeric explorers
    int num1, num2;
    float decNum;

    // Gather our explorers from the user
    printf("Enter an integer, fearless adventurer: ");
    scanf("%d", &num1);
    printf("Now, braveheart, enter another integer: ");
    scanf("%d", &num2);
    printf("Finally, oh valiant one, enter a decimal number: ");
    scanf("%f", &decNum);

    // Let's play with our explorers!

    // Addition: The power of combining
    int sum = num1 + num2;
    printf("Behold, the grand sum: %d\n", sum);

    // Subtraction: The art of taking away
    int diff = num1 - num2;
    printf("Fear not, for here's the daring difference: %d\n", diff);

    // Multiplication: The dance of multiples
    int product = num1 * num2;
    printf("Witness the magical product: %d\n", product);

    // Division: The quest for fractions
    float quotient = (float)num1 / num2;
    printf("Prepare yourself for the elusive quotient: %.2f\n", quotient);

    // Modulo: The guardian of remainders
    int remainder = num1 % num2;
    printf("Behold the mysterious remainder: %d\n", remainder);

    // Absolute value: The strength within
    int absoluteNum = abs(num2);
    printf("Marvel at the absolute value: %d\n", absoluteNum);

    // Power: The might of exponentiation
    float power = pow(decNum, 2);
    printf("Witness the towering power: %.2f\n", power);

    // Square root: The hunt for the hidden value
    float squareRoot = sqrt(decNum);
    printf("Uncover the enigmatic square root: %.2f\n", squareRoot);

    // Trigonometric tango: Embracing angles
    float angle = 45 * (M_PI / 180); // Converting degrees to radians
    float sine = sin(angle);
    float cosine = cos(angle);
    printf("Prepare for the trigonometric waltz: sine %.2f, cosine %.2f\n", sine, cosine);

    // Goodbye, brave explorers!
    printf("Farewell, my intrepid adventurers. May your journey through the world of numbers continue to inspire!\n");

    return 0;
}