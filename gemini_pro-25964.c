//GEMINI-pro DATASET v1.0 Category: Prime Number Generator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>

// Function to check if a number is prime
int is_prime(int n) {
    if (n <= 1) {
        return 0;
    }
    for (int i = 2; i <= n / 2; ++i) {
        if (n % i == 0) {
            return 0;
        }
    }
    return 1;
}

// Function to print a specified number of prime numbers
void print_primes(int n) {
    int count = 0;
    int number = 2;
    while (count < n) {
        if (is_prime(number)) {
            printf("%d ", number);
            count++;
        }
        number++;
    }
    printf("\n");
}

// Function to generate a random prime number
int generate_prime(int n) {
    while (1) {
        int random_number = rand() % n + 1;
        if (is_prime(random_number)) {
            return random_number;
        }
    }
}

// Function to find the sum of the digits of a number
int sum_of_digits(int n) {
    int sum = 0;
    while (n > 0) {
        sum += n % 10;
        n /= 10;
    }
    return sum;
}

// Function to find the largest prime factor of a number
int largest_prime_factor(int n) {
    int largest_prime_factor = 1;
    for (int i = 2; i <= n / 2; ++i) {
        if (n % i == 0 && is_prime(i)) {
            largest_prime_factor = i;
        }
    }
    return largest_prime_factor;
}

// Function to find the smallest prime factor of a number
int smallest_prime_factor(int n) {
    for (int i = 2; i <= n / 2; ++i) {
        if (n % i == 0 && is_prime(i)) {
            return i;
        }
    }
    return -1;
}

// Function to find the number of prime factors of a number
int number_of_prime_factors(int n) {
    int count = 0;
    for (int i = 2; i <= n / 2; ++i) {
        if (n % i == 0 && is_prime(i)) {
            count++;
        }
    }
    return count;
}

// Function to check if a number is a power of a prime number
int is_power_of_prime(int n) {
    if (n <= 1) {
        return 0;
    }
    for (int i = 2; i <= n / 2; ++i) {
        if (n % i == 0 && is_prime(i)) {
            while (n % i == 0) {
                n /= i;
            }
            if (n == 1) {
                return 1;
            }
        }
    }
    return 0;
}

// Function to find the square root of a number using the Babylonian method
int square_root(int n) {
    int x = n / 2;
    int y = 0;
    while (x != y) {
        y = x;
        x = (n / y + y) / 2;
    }
    return x;
}

// Function to find the cube root of a number using the Babylonian method
int cube_root(int n) {
    int x = n / 3;
    int y = 0;
    while (x != y) {
        y = x;
        x = (n / (x * x) + 2 * x) / 3;
    }
    return x;
}

// Function to find the factorial of a number using recursion
int factorial(int n) {
    if (n == 0) {
        return 1;
    } else {
        return n * factorial(n - 1);
    }
}

// Function to find the sum of the digits of a number using recursion
int sum_of_digits_recursive(int n) {
    if (n == 0) {
        return 0;
    } else {
        return n % 10 + sum_of_digits_recursive(n / 10);
    }
}

int main() {
    // Print the first 100 prime numbers
    print_primes(100);

    // Generate a random prime number between 1 and 100
    int random_prime = generate_prime(100);
    printf("Random prime number: %d\n", random_prime);

    // Find the sum of the digits of a number
    int sum_of_digits_result = sum_of_digits(12345);
    printf("Sum of the digits of 12345: %d\n", sum_of_digits_result);

    // Find the largest prime factor of a number
    int largest_prime_factor_result = largest_prime_factor(600851475143);
    printf("Largest prime factor of 600851475143: %d\n", largest_prime_factor_result);

    // Find the smallest prime factor of a number
    int smallest_prime_factor_result = smallest_prime_factor(600851475143);
    printf("Smallest prime factor of 600851475143: %d\n", smallest_prime_factor_result);

    // Find the number of prime factors of a number
    int number_of_prime_factors_result = number_of_prime_factors(600851475143);
    printf("Number of prime factors of 600851475143: %d\n", number_of_prime_factors_result);

    // Check if a number is a power of a prime number
    int is_power_of_prime_result = is_power_of_prime(1024);
    printf("Is 1024 a power of a prime number? %s\n", is_power_of_prime_result ? "Yes" : "No");

    // Find the square root of a number using the Babylonian method
    int square_root_result = square_root(12345);
    printf("Square root of 12345 using the Babylonian method: %d\n", square_root_result);

    // Find the cube root of a number using the Babylonian method
    int cube_root_result = cube_root(12345);
    printf("Cube root of 12345 using the Babylonian method: %d\n", cube_root_result);

    // Find the factorial of a number using recursion
    int factorial_result = factorial(5);
    printf("Factorial of 5 using recursion: %d\n", factorial_result);

    // Find the sum of the digits of a number using recursion
    int sum_of_digits_recursive_result = sum_of_digits_recursive(12345);
    printf("Sum of the digits of 12345 using recursion: %d\n", sum_of_digits_recursive_result);

    return 0;
}