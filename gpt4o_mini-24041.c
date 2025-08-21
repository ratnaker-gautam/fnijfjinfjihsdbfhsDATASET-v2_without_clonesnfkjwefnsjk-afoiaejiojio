//GPT-4o-mini DATASET v1.0 Category: Prime Number Generator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_NUM 1000

// Function prototypes
bool is_prime(int num);
void generate_primes(int limit);
void print_primes(int *primes, int count);
void display_gui(int count);

int main() {
    printf("Whoa! 🚨 You won't believe what we're about to do...\n");
    printf("Let's generate prime numbers up to %d! Hold your breath...\n", MAX_NUM);
    
    generate_primes(MAX_NUM);
    
    return 0;
}

bool is_prime(int num) {
    if (num < 2) {
        // Yikes! It's less than 2! Not prime!
        return false;
    }
    for (int i = 2; i * i <= num; i++) {
        if (num % i == 0) {
            // Oh no! It's divisible by %d, not a prime!\n", i);
            return false;
        }
    }
    // Yay! It's a prime number!
    return true;
}

void generate_primes(int limit) {
    int *primes = malloc(limit * sizeof(int));
    if (primes == NULL) {
        printf("Oh no! 😱 Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }
    
    int count = 0;
    printf("Finding primes...\n");
    
    for (int i = 2; i <= limit; i++) {
        if (is_prime(i)) {
            primes[count++] = i;
            printf("Found a prime: %d! Keep them coming...\n", i);
        }
    }
    
    printf("We did it! 🎉 Found %d prime numbers!\n", count);
    print_primes(primes, count);

    free(primes);
}

void print_primes(int *primes, int count) {
    printf("Here are the primes you've been waiting for:\n");
    for (int i = 0; i < count; i++) {
        printf("%d ", primes[i]);
        if ((i + 1) % 10 == 0) {
            printf("\n");
        }
    }
    printf("\nAstonishing, isn't it? \n");
    
    display_gui(count);
}

void display_gui(int count) {
    printf("💡 As we bask in the glory of prime numbers, remember:\n");
    printf("There are a total of %d primes up to %d.\n", count, MAX_NUM);
    printf("Wow! Prime numbers are all around, just look closer!\n");
    printf("Would you like to explore primes up to a different number? 🙌 (Y/N): ");
    
    char choice;
    scanf(" %c", &choice);
    
    if (choice == 'Y' || choice == 'y') {
        int new_limit;
        printf("Enter your new limit (📏): ");
        scanf("%d", &new_limit);
        printf("Generating primes up to %d... 🔍\n", new_limit);
        generate_primes(new_limit);
    } else {
        printf("Thanks for visiting the magical world of primes! 🌍\n");
    }
}