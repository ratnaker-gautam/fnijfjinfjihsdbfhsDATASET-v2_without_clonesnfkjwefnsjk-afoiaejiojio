//GPT-4o-mini DATASET v1.0 Category: Arithmetic ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

void surprise_message() {
    printf("🎉 Surprise! You've stumbled upon an amazing arithmetic program! 🎉\n");
    printf("Let's make some magical calculations and have fun!\n\n");
}

int generate_random_number(int upper_limit) {
    return rand() % upper_limit;
}

void addition(int num1, int num2) {
    printf("✨ Adding %d and %d... ", num1, num2);
    printf("The result is: %d\n", num1 + num2);
}

void subtraction(int num1, int num2) {
    printf("✨ Subtracting %d from %d... ", num2, num1);
    printf("The result is: %d\n", num1 - num2);
}

void multiplication(int num1, int num2) {
    printf("✨ Multiplying %d and %d... ", num1, num2);
    printf("The result is: %d\n", num1 * num2);
}

void division(int num1, int num2) {
    if (num2 != 0) {
        printf("✨ Dividing %d by %d... ", num1, num2);
        printf("The result is: %.2f\n", (float)num1 / num2);
    } else {
        printf("😱 Uh-oh! Division by zero is not allowed!\n");
    }
}

void modulus(int num1, int num2) {
    if (num2 != 0) {
        printf("✨ The modulus of %d and %d... ", num1, num2);
        printf("The result is: %d\n", num1 % num2);
    } else {
        printf("😱 Uh-oh! Can't perform modulus by zero!\n");
    }
}

int main() {
    srand(time(0)); // Seed the random number generator

    surprise_message();

    int num1 = generate_random_number(MAX_NUM);
    int num2 = generate_random_number(MAX_NUM);

    printf("🌟 Your magical numbers are: %d and %d\n", num1, num2);
    
    addition(num1, num2);
    subtraction(num1, num2);
    multiplication(num1, num2);
    division(num1, num2);
    modulus(num1, num2);

    // Let's spice things up with a bit more complexity
    printf("\n🌈 Let's perform some compound operations!\n");

    // Calculating (num1 + num2) * (num1 - num2)
    int sum = num1 + num2;
    int diff = num1 - num2;
    int compound_result = sum * diff;
    printf("✨ First, we calculate (num1 + num2) * (num1 - num2) = %d * %d\n", sum, diff);
    printf("✨ The result of our compound operation is: %d\n", compound_result);

    // Randomly choose to do more work with the numbers
    int operation_choice = generate_random_number(5);
    
    printf("\n🌀 Let's make a choice on an operation to perform!\n");
    
    switch (operation_choice) {
        case 0:
            printf("🔄 Surprise! New operation: Addition!\n");
            addition(num1, num2);
            break;
        case 1:
            printf("🔄 Surprise! New operation: Subtraction!\n");
            subtraction(num1, num2);
            break;
        case 2:
            printf("🔄 Surprise! New operation: Multiplication!\n");
            multiplication(num1, num2);
            break;
        case 3:
            printf("🔄 Surprise! New operation: Division!\n");
            division(num1, num2);
            break;
        case 4:
            printf("🔄 Surprise! New operation: Modulus!\n");
            modulus(num1, num2);
            break;
        default:
            printf("❌ Unexpected error in operation choice!\n");
            break;
    }

    printf("\n🎊 Thank you for exploring arithmetic surprises with us! 🎊\n");
    return 0;
}