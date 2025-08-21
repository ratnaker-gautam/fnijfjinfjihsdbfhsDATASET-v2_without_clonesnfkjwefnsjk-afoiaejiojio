//Falcon-180B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define MAX_TERMS 1000
#define MAX_DIGITS 20

typedef struct {
    int num;
    char str[MAX_DIGITS];
} term;

void init_term(term *t, int num) {
    t->num = num;
    sprintf(t->str, "%d", num);
}

void print_term(term *t) {
    printf("%s ", t->str);
}

void fibonacci_visualizer() {
    int num;
    term terms[MAX_TERMS];
    int terms_count = 0;

    printf("Enter the number of terms to generate: ");
    scanf("%d", &num);

    srand(time(NULL));
    init_term(&terms[terms_count++], 0);
    init_term(&terms[terms_count++], 1);

    for (int i = 2; i < num; i++) {
        int j = rand() % i;
        term sum;
        add(&sum, &terms[j], &terms[i - 1]);
        terms[terms_count++] = sum;
    }

    printf("\nFibonacci Sequence: ");
    for (int i = 0; i < terms_count; i++) {
        print_term(&terms[i]);
    }
}

void add(term *sum, term *a, term *b) {
    int carry = 0;
    int len_a = strlen(a->str);
    int len_b = strlen(b->str);
    int len_sum = len_a > len_b? len_a : len_b;

    for (int i = 0; i < len_sum; i++) {
        int c = carry;
        int num = (i < len_a? a->num : 0) + (i < len_b? b->num : 0) + c;
        sum->str[i] = num % 10 + '0';
        carry = num / 10;
    }

    while (carry) {
        sum->str[len_sum++] = carry % 10 + '0';
        carry /= 10;
    }

    sum->num = atoi(sum->str);
}

int main() {
    fibonacci_visualizer();
    return 0;
}