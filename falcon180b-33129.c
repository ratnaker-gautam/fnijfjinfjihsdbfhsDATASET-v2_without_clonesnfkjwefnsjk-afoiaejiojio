//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000

int main() {
    int i, j, n, m, sum = 0;
    int a[MAX_SIZE], b[MAX_SIZE];
    int *p, *q;

    srand(time(NULL));
    for (i = 0; i < MAX_SIZE; i++) {
        a[i] = rand() % 100;
    }

    printf("Enter the size of the array: ");
    scanf("%d", &n);
    printf("Enter the elements of the array:\n");

    for (i = 0; i < n; i++) {
        scanf("%d", &a[i]);
    }

    printf("Enter the size of the second array: ");
    scanf("%d", &m);

    for (i = 0; i < m; i++) {
        scanf("%d", &b[i]);
    }

    p = a;
    q = b;

    while (p < a + n && q < b + m) {
        if (*p < *q) {
            sum += *p;
            p++;
        } else {
            sum += *q;
            q++;
        }
    }

    while (p < a + n) {
        sum += *p;
        p++;
    }

    while (q < b + m) {
        sum += *q;
        q++;
    }

    printf("The sum of the elements in the first array is %d\n", sum);

    return 0;
}