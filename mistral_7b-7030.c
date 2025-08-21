//MISTRAL-7B DATASET v1.0 Category: Prime Number Generator ; Style: artistic
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 51
#define HEIGHT 11

typedef struct {
    int number;
    bool is_prime;
} number_t;

void print_ascii_art(number_t numbers[WIDTH + 2]);
int is_prime(int number);
void generate_primes(number_t numbers[WIDTH + 2]);

int main() {
    srand(time(NULL));
    number_t numbers[WIDTH + 2];

    printf("Prime Numbers Generator\n");
    printf("-------------------------\n");
    generate_primes(numbers);
    print_ascii_art(numbers);

    return 0;
}

void print_ascii_art(number_t numbers[WIDTH + 2]) {
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (numbers[j].number > 1 && numbers[j].is_prime) {
                printf("%c", i < 2 ? ' ' : (numbers[j].number > 9 ? '*' : numbers[j].number + '0'));
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int is_prime(int number) {
    if (number <= 1) return 0;

    for (int i = 2; i * i <= number; i++) {
        if (number % i == 0) return 0;
    }

    return 1;
}

void generate_primes(number_t numbers[WIDTH + 2]) {
    int i, count = 0;

    numbers[0].number = 0;
    numbers[0].is_prime = false;
    numbers[WIDTH + 1].number = 1;
    numbers[WIDTH + 1].is_prime = false;

    for (i = 2; count < WIDTH; i++) {
        if (is_prime(i)) {
            numbers[count].number = i;
            numbers[count++].is_prime = true;
        }
    }
}