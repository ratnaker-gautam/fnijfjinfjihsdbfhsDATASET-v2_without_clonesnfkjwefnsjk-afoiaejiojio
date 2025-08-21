//MISTRAL-7B DATASET v1.0 Category: Prime Number Generator ; Style: cheerful
#include <stdio.h>
#include <stdbool.h>
#include <math.h>
#include <time.h>
#include <stdlib.h>
// Cheerful prime number generator function
bool is_prime(int number) {
    if (number <= 1) {
        return false;
    }
    for (int i = 2; i <= sqrt(number); i++) {
        if (number % i == 0) {
            return false;
        }
    }
    return true;
}
// Function to print numbers in a cheerful way
void print_number_cheerfully(int number) {
    switch (number % 10) {
        case 0:
            printf("%d is a joyful zero!\n", number);
            break;
        case 1:
            printf("%d is a happy one!\n", number);
            break;
        case 2:
            printf("%d is a fabulous two!\n", number);
            break;
        case 3:
            printf("%d is a groovy three!\n", number);
            break;
        case 4:
            printf("%d is a cool four!\n", number);
            break;
        case 5:
            printf("%d is a fabulous five!\n", number);
            break;
        case 6:
            printf("%d is a swell six!\n", number);
            break;
        case 7:
            printf("%d is a wonderful seven!\n", number);
            break;
        case 8:
            printf("%d is a great eight!\n", number);
            break;
        case 9:
            printf("%d is a terrific nine!\n", number);
            break;
        default:
            printf("%d is a prime number with a cheerful heart!\n", number);
            break;
    }
}
int main() {
    srand(time(NULL)); // Seed the random number generator
    int prime_count = 0;
    int number;
    printf("Generating cheerful prime numbers:\n");
    do {
        number = rand() % 100 + 1; // Generate a random number between 1 and 100
        if (is_prime(number)) {
            print_number_cheerfully(number);
            prime_count++;
        }
    } while (prime_count < 10); // Generate 10 cheerful prime numbers
    printf("Done! Generated %d cheerful prime numbers.\n", prime_count);
    return 0;
}