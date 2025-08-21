//GPT-4o-mini DATASET v1.0 Category: Prime Number Generator ; Style: innovative
#include <stdio.h>
#include <stdbool.h>
#include <math.h>

#define MAX_LIMIT 1000  // Define the upper limit for prime numbers

// Function to check if a number is prime
bool is_prime(int num) {
    if (num <= 1) return false;           // 0 and 1 are not prime
    if (num <= 3) return true;            // 2 and 3 are prime

    if (num % 2 == 0 || num % 3 == 0) return false;  // Exclude multiples of 2 and 3

    for (int i = 5; i * i <= num; i += 6) {
        if (num % i == 0 || num % (i + 2) == 0) return false; // Check divisibility
    }

    return true;
}

// Function to generate and display prime numbers
void generate_primes(int limit) {
    printf("Prime numbers up to %d are:\n", limit);
    for (int i = 2; i <= limit; i++) {
        if (is_prime(i)) {
            printf("%d ", i);  // Print the prime number
        }
    }
    printf("\n");
}

// Function for interactive user input of the upper limit
int get_user_input() {
    int limit;

    printf("Enter the upper limit for prime number generation (up to %d): ", MAX_LIMIT);
    while (1) {  // Loop until valid input is given
        if (scanf("%d", &limit) != 1 || limit < 2 || limit > MAX_LIMIT) {
            printf("Invalid input! Please enter a number between 2 and %d: ", MAX_LIMIT);
            while (getchar() != '\n');  // Clear invalid input
        } else {
            break;  // Valid input
        }
    }
    
    return limit;
}

// Function to draw a decorative line
void draw_line() {
    for (int i = 0; i < 50; i++) {
        printf("=");
    }
    printf("\n");
}

int main() {
    // Greeting and introduction
    printf("Welcome to the Prime Number Generator!\n");
    draw_line();
    
    // Get upper limit from user
    int limit = get_user_input();
    
    // Generate and display prime numbers
    generate_primes(limit);
    
    // Farewell message
    printf("Thank you for using the Prime Number Generator! Goodbye!\n");
    draw_line();

    return 0;  // Return success
}