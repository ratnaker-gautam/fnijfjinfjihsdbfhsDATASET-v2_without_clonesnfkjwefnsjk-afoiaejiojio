//LLAMA2-13B DATASET v1.0 Category: Data mining ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_LENGTH 1000
#define MAX_DIGITS 5

typedef struct {
    int len;
    int digits[MAX_DIGITS];
} number_t;

void init_number(number_t *num) {
    num->len = 0;
    num->digits[0] = 0;
}

void add_digit(number_t *num, int digit) {
    if (num->len >= MAX_DIGITS) {
        printf("Oops! The number is too long!\n");
        return;
    }
    num->digits[num->len] = digit;
    num->len++;
}

void print_number(number_t *num) {
    int i;
    for (i = 0; i < num->len; i++) {
        printf("%d", num->digits[i]);
    }
    printf("\n");
}

int main() {
    number_t num;
    init_number(&num);

    // Generate a random number
    int random = rand() % 10;
    add_digit(&num, random);

    // Generate another random number
    random = rand() % 10;
    add_digit(&num, random);

    // Generate a third random number
    random = rand() % 10;
    add_digit(&num, random);

    // Print the number
    print_number(&num);

    return 0;
}