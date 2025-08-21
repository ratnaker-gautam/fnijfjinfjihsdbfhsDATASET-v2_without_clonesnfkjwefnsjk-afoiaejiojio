//GEMINI-pro DATASET v1.0 Category: Arithmetic ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct {
    int a;
    int b;
} pair;

pair add_pair(pair p1, pair p2) {
    pair result;
    result.a = p1.a + p2.a;
    result.b = p1.b + p2.b;
    return result;
}

pair subtract_pair(pair p1, pair p2) {
    pair result;
    result.a = p1.a - p2.a;
    result.b = p1.b - p2.b;
    return result;
}

pair multiply_pair(pair p1, pair p2) {
    pair result;
    result.a = p1.a * p2.a;
    result.b = p1.b * p2.b;
    return result;
}

pair divide_pair(pair p1, pair p2) {
    if (p2.a == 0 || p2.b == 0) {
        fprintf(stderr, "Error: division by zero\n");
        exit(1);
    }
    pair result;
    result.a = p1.a / p2.a;
    result.b = p1.b / p2.b;
    return result;
}

bool is_pair_equal(pair p1, pair p2) {
    return p1.a == p2.a && p1.b == p2.b;
}

void print_pair(pair p) {
    printf("(%d, %d)", p.a, p.b);
}

int main() {
    pair p1 = {1, 2};
    pair p2 = {3, 4};

    printf("p1 = ");
    print_pair(p1);
    printf("\np2 = ");
    print_pair(p2);

    pair sum = add_pair(p1, p2);
    printf("\nSum of p1 and p2: ");
    print_pair(sum);

    pair difference = subtract_pair(p1, p2);
    printf("\nDifference of p1 and p2: ");
    print_pair(difference);

    pair product = multiply_pair(p1, p2);
    printf("\nProduct of p1 and p2: ");
    print_pair(product);

    pair quotient = divide_pair(p1, p2);
    printf("\nQuotient of p1 and p2: ");
    print_pair(quotient);

    bool equal = is_pair_equal(p1, p2);
    printf("\nAre p1 and p2 equal? %s", equal ? "Yes" : "No");

    return 0;
}