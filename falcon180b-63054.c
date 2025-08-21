//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBERS 1000
#define MAX_DIGITS 10

typedef struct {
    int num_digits;
    int num;
} Number;

void generate_random_number(Number *num) {
    int i;
    int num_digits = rand() % MAX_DIGITS + 1;
    num->num_digits = num_digits;
    num->num = rand() % (int)pow(10, num_digits) + 1;
    for (i = num_digits - 1; i >= 0; i--) {
        num->num /= 10;
    }
}

int compare_numbers(const void *a, const void *b) {
    const Number *num1 = a;
    const Number *num2 = b;
    return num1->num - num2->num;
}

void print_numbers(Number *numbers, int num_numbers) {
    int i;
    for (i = 0; i < num_numbers; i++) {
        printf("%d\n", numbers[i].num);
    }
}

int main() {
    srand(time(NULL));
    Number numbers[MAX_NUMBERS];
    int num_numbers = 0;

    while (num_numbers < MAX_NUMBERS) {
        Number num;
        generate_random_number(&num);
        int j;
        for (j = 0; j < num_numbers; j++) {
            if (num.num == numbers[j].num) {
                break;
            }
        }
        if (j == num_numbers) {
            numbers[num_numbers++] = num;
        }
    }

    qsort(numbers, num_numbers, sizeof(Number), compare_numbers);

    printf("Random numbers:\n");
    print_numbers(numbers, num_numbers);

    return 0;
}