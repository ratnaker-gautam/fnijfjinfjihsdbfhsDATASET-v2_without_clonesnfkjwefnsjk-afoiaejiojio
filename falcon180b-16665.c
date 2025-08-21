//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 1000

int main() {
    int i, j, k, n, m, sum = 0, count = 0;
    int arr[MAX];

    srand(time(0));
    for (i = 0; i < MAX; i++) {
        arr[i] = rand() % 101;
    }

    printf("Enter the number of elements to be added: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        printf("Enter element %d: ", i + 1);
        scanf("%d", &arr[i]);
    }

    printf("\nThe array is: ");
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }

    printf("\nEnter the number of elements to be multiplied: ");
    scanf("%d", &m);

    for (i = 0; i < m; i++) {
        printf("Enter element %d: ", i + 1);
        scanf("%d", &arr[n + i]);
    }

    for (i = 0; i < n + m; i++) {
        if (arr[i] % 2 == 0) {
            sum += arr[i];
            count++;
        }
    }

    if (count == 0) {
        printf("\nThere are no even numbers in the array.\n");
    } else {
        printf("\nThe sum of even numbers in the array is: %d\n", sum);
    }

    return 0;
}