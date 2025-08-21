//MISTRAL-7B DATASET v1.0 Category: Arithmetic ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <time.h>

// Function to check if a number is prime
int isPrime(int num) {
    if (num <= 1)
        return 0;

    for (int i = 2; i <= sqrt(num); i++) {
        if (num % i == 0)
            return 0;
    }

    return 1;
}

// Function to reverse the digits of a number
int reverse(int num) {
    int rev = 0;

    while (num > 0) {
        int digit = num % 10;
        rev = rev * 10 + digit;
        num /= 10;
    }

    return rev;
}

// Function to find the largest palindrome number in a given range
int findLargestPalindrome(int start, int end) {
    int largestPalindrome = 0;

    for (int i = start; i <= end; i++) {
        int number = i;
        int reversedNumber = 0;

        // Find the reverse of the number
        while (number > 0) {
            int digit = number % 10;
            reversedNumber = reversedNumber * 10 + digit;
            number /= 10;
        }

        // Check if the number and its reverse are equal and greater than the previous largest palindrome number
        if (number == reversedNumber && (largestPalindrome == 0 || number > largestPalindrome)) {
            largestPalindrome = number;
        }
    }

    return largestPalindrome;
}

// Function to print the digits of a number in reverse order
void printDigitsInReverseOrder(int num) {
    int reversedNumber = reverse(num);

    if (num < 0) {
        printf("-");
        reversedNumber *= -1;
    }

    while (reversedNumber > 0) {
        int digit = reversedNumber % 10;
        printf("%d", digit);
        reversedNumber /= 10;
    }
}

// Function to generate prime numbers in a given range and print them in reverse order
void printPrimesInReverseOrder(int start, int end) {
    printf("Primes in the range [%d, %d] printed in reverse order:\n", start, end);

    for (int i = end; i >= start; i--) {
        if (isPrime(i)) {
            printf("%d ", i);
        }
    }

    printf("\n");
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate a random number between 100 and 999
    int number = rand() % 900 + 100;

    printf("The number generated is: ");
    printDigitsInReverseOrder(number);
    printf("\n");

    // Find the largest palindrome number in the range [111, 999] and print it
    int largestPalindrome = findLargestPalindrome(111, 999);
    printf("The largest palindrome number in the range [111, 999] is: %d\n", largestPalindrome);

    // Generate prime numbers in the range [10, 50] and print them in reverse order
    int start = 10;
    int end = 50;
    printPrimesInReverseOrder(start, end);

    return 0;
}