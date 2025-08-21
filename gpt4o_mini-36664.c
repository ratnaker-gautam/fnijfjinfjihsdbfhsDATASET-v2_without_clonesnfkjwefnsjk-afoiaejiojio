//GPT-4o-mini DATASET v1.0 Category: Recursive ; Style: Donald Knuth
#include <stdio.h>
#include <math.h>

// Function to calculate the nth digit of Pi in base 16
double pi_digit(int k) {
    double sum = 0.0;
    for (int j = 0; j <= k; j++) {
        sum += (1.0 / pow(16, k - j)) * 
               (   (4.0 / (8 * j + 1)) - 
                   (2.0 / (8 * j + 4)) - 
                   (1.0 / (8 * j + 5)) - 
                   (1.0 / (8 * j + 6)) );
    }
    return sum - floor(sum);
}

// Recursive function to calculate the nth digit of Pi and print it
void pi_recursive(int k) {
    if (k < 0) {
        return;
    }

    double digit = pi_digit(k);
    printf("Digit %d of Pi in hexadecimal: %X\n", k, (int)(digit * 16));
    
    // Recursive call for the previous digit
    pi_recursive(k - 1);
}

// Helper function to print digits in reverse order
void print_pi_digits(int n) {
    printf("Calculating the first %d digits of Pi in hexadecimal:\n", n);
    pi_recursive(n - 1); // Start from the nth digit and go backwards
}

// Main function to read user input and trigger calculations
int main() {
    int n;
    
    printf("Enter the number of hexadecimal digits of Pi to compute: ");
    scanf("%d", &n);
    
    if (n <= 0) {
        printf("Please enter a positive integer greater than zero.\n");
        return 1;
    }
    
    print_pi_digits(n);
    
    return 0;
}