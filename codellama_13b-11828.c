//Code Llama-13B DATASET v1.0 Category: Data mining ; Style: Ken Thompson
/*
 * Data Mining Example Program
 * By Ken Thompson
 */

#include <stdio.h>

int main() {
    int i, j, k;
    int a[100], b[100], c[100];

    /* Initialize arrays */
    for (i = 0; i < 100; i++) {
        a[i] = i;
        b[i] = i * i;
        c[i] = i * i * i;
    }

    /* Print arrays */
    for (i = 0; i < 100; i++) {
        printf("a[%d] = %d, b[%d] = %d, c[%d] = %d\n", i, a[i], i, b[i], i, c[i]);
    }

    /* Sort arrays */
    for (i = 0; i < 100; i++) {
        for (j = i + 1; j < 100; j++) {
            if (a[i] > a[j]) {
                k = a[i];
                a[i] = a[j];
                a[j] = k;
            }
        }
    }

    for (i = 0; i < 100; i++) {
        for (j = i + 1; j < 100; j++) {
            if (b[i] > b[j]) {
                k = b[i];
                b[i] = b[j];
                b[j] = k;
            }
        }
    }

    for (i = 0; i < 100; i++) {
        for (j = i + 1; j < 100; j++) {
            if (c[i] > c[j]) {
                k = c[i];
                c[i] = c[j];
                c[j] = k;
            }
        }
    }

    /* Print sorted arrays */
    for (i = 0; i < 100; i++) {
        printf("a[%d] = %d, b[%d] = %d, c[%d] = %d\n", i, a[i], i, b[i], i, c[i]);
    }

    return 0;
}