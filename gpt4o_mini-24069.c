//GPT-4o-mini DATASET v1.0 Category: Arithmetic ; Style: Romeo and Juliet
#include <stdio.h>

void performArithmetic(int a, int b, int *sum, int *diff, int *product, float *quotient) {
    *sum = a + b;              // The union of their hearts
    *diff = a - b;             // The distance between their worlds
    *product = a * b;          // Their love multiplicative
    if (b != 0) {
        *quotient = (float)a / b; // Dividing their sorrow
    } else {
        *quotient = 0; // No division by zero, lest we bring chaos to Verona
    }
}

void printResults(const char *name, int sum, int diff, int product, float quotient) {
    printf("Alas, %s, let us review our fateful calculations:\n", name);
    printf("Sum (Union of Hearts) is: %d\n", sum);
    printf("Difference (Separation of Souls) is: %d\n", diff);
    printf("Product (Endless Love) is: %d\n", product);
    printf("Quotient (Sorrow Divided) is: %.2f\n", quotient);
}

int main() {
    // Our star-crossed lovers
    int romeo = 15;  // Values representing Romeo's passion
    int juliet = 10; // Values representing Juliet's love

    // Variables to hold results of their calculations
    int sum, diff, product;
    float quotient;

    // As they unite in heart, let us perform arithmetic
    performArithmetic(romeo, juliet, &sum, &diff, &product, &quotient);
    
    // The tragic fate reveals their numbers
    printf("In fair Verona, where we lay our scene...\n\n");
    
    // Presenting results for Romeo
    printResults("Romeo", sum, diff, product, quotient);
    
    // A pause in their story
    printf("\nAh, but what of Juliet?\n\n");

    // Performing the same calculations for Juliet
    performArithmetic(juliet, romeo, &sum, &diff, &product, &quotient);

    // Presenting results for Juliet
    printResults("Juliet", sum, diff, product, quotient);
    
    // The closing of their tragic tale
    printf("\nThus, dear friends, though they are apart, in numbers we find their ever-beating hearts.\n");
    printf("For as long as these operations endure, a part of them shall always remain pure.\n");

    return 0;
}