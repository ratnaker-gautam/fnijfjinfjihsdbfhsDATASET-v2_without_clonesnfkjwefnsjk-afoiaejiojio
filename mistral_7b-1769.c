//MISTRAL-7B DATASET v1.0 Category: Prime Number Generator ; Style: puzzling
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>

#define MIN_NUMBER 2
#define MAX_NUMBER 2147483647
#define BUFFER_SIZE 100

void generate_numbers(int *numbers, int limit);
bool is_prime(int number);
void print_numbers(int *numbers, int count);

int main() {
    srand(time(NULL));
    int prime_numbers[BUFFER_SIZE];
    int prime_count = 0;

    generate_numbers(prime_numbers, prime_count);

    printf("Enigmatic Prime Numbers:\n");
    print_numbers(prime_numbers, prime_count);

    return 0;
}

void generate_numbers(int *numbers, int limit) {
    int number = 0;

    for (int i = 0; i < limit; i++) {
        do {
            number = rand() % (MAX_NUMBER - MIN_NUMBER + 1) + MIN_NUMBER;
        } while (!is_prime(number));

        numbers[i] = number;
        limit++;
    }
}

bool is_prime(int number) {
    if (number <= 1) return false;

    for (int divisor = 2; divisor * divisor <= number; divisor++) {
        if (number % divisor == 0) {
            return false;
        }
    }

    return true;
}

void print_numbers(int *numbers, int count) {
    for (int i = 0; i < count; i++) {
        printf("%d ", numbers[i]);
    }

    printf("\n");
}