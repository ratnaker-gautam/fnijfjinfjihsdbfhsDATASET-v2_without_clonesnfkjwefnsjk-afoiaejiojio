//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 1024
#define MAGIC_NUMBER 42

typedef struct {
    int num;
    int den;
} fraction;

fraction add(fraction a, fraction b) {
    fraction res;
    res.num = a.num * b.den + b.num * a.den;
    res.den = a.den * b.den;
    return res;
}

fraction mul(fraction a, fraction b) {
    fraction res;
    res.num = a.num * b.num;
    res.den = a.den * b.den;
    return res;
}

int main() {
    srand(time(NULL));

    fraction a, b, c;
    int i, j;

    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            a.num = rand() % 100;
            a.den = rand() % 10;
            b.num = rand() % 100;
            b.den = rand() % 10;

            c = add(a, b);
            printf("(a + b) = %d/%d = %d/%d\n", a.num, a.den, b.num, b.den, c.num, c.den);

            c = mul(a, b);
            printf("(a * b) = %d/%d = %d/%d\n", a.num, a.den, b.num, b.den, c.num, c.den);
        }
    }

    return 0;
}