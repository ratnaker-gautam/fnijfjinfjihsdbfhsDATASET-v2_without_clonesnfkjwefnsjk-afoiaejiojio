//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define INF 1000000000

int main() {
    int n, m;
    long long a, b, c, d, e, f;
    char op[2];

    scanf("%d%c%ld%ld%ld%ld%ld", &n, &op[0], &a, &b, &c, &d, &e, &f);

    if (n == 0) {
        printf("0\n");
        return 0;
    }

    if (op[0] == '+') {
        c = a + b;
    } else if (op[0] == '-') {
        c = a - b;
    } else if (op[0] == '*') {
        c = a * b;
    } else if (op[0] == '/') {
        c = a / b;
    } else if (op[0] == '%') {
        c = fmod(a, b);
    } else if (op[0] == '^') {
        c = pow(a, b);
    } else if (op[0] == '&') {
        c = a & b;
    } else if (op[0] == '|') {
        c = a | b;
    } else if (op[0] == '~') {
        c = ~a;
    } else {
        printf("Invalid operator\n");
        return 0;
    }

    if (c > INF) {
        c = INF;
    } else if (c < -INF) {
        c = -INF;
    }

    printf("%lld\n", c);

    return 0;
}