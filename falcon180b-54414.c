//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define N 1000000

int main() {
    int i, j, k;
    double a[N], b[N], c[N];
    double *ptr1, *ptr2, *ptr3;
    double sum;

    for (i = 0; i < N; i++) {
        a[i] = 1.0;
        b[i] = 2.0;
        c[i] = 0.0;
    }

    for (k = 0; k < 10; k++) {
        for (i = 0; i < N; i += 3) {
            ptr1 = &a[i];
            ptr2 = &b[i];
            ptr3 = &c[i];

            for (j = 0; j < N; j += 3) {
                sum = 0.0;

                sum += (*ptr1) * (*ptr2);
                sum += (*ptr2) * (*ptr3);
                sum += (*ptr3) * (*ptr1);

                (*ptr1) += sum;
                (*ptr2) += sum;
                (*ptr3) += sum;

                ptr1 += 3;
                ptr2 += 3;
                ptr3 += 3;
            }
        }
    }

    for (i = 0; i < N; i++) {
        if (a[i]!= 1.0 || b[i]!= 2.0 || c[i]!= 0.0) {
            printf("Error: Invalid result\n");
            exit(0);
        }
    }

    printf("Test passed\n");

    return 0;
}