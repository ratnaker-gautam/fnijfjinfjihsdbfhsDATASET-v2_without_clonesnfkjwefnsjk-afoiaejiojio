//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int n, i, j, k, l, m, o, p, q, r, s, t, u, v, w, x, y, z;
    int a, b, c, d, e, f, g, h, i1, j1, k1, l1, m1, n1, o1, p1, q1, r1, s1, t1, u1, v1, w1, x1, y1, z1;
    int sum = 0;
    int count = 0;
    int max = 0;
    int min = 1000000;
    int avg;
    int mode[100];
    int freq[100];

    srand(time(NULL));

    for (i = 0; i < 100; i++) {
        mode[i] = 0;
        freq[i] = 0;
    }

    printf("Enter the number of integers: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        printf("Enter an integer: ");
        scanf("%d", &a);

        sum += a;

        if (a > max) {
            max = a;
        }

        if (a < min) {
            min = a;
        }

        freq[a]++;
    }

    avg = sum / n;

    printf("\nSum: %d\n", sum);
    printf("Average: %.2f\n", avg);
    printf("Minimum: %d\n", min);
    printf("Maximum: %d\n", max);

    for (i = 0; i < 100; i++) {
        if (freq[i] > mode[0]) {
            mode[0] = freq[i];
        }
    }

    printf("\nMode: %d\n", mode[0]);

    return 0;
}