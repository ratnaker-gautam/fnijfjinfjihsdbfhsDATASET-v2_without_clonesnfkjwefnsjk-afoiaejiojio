//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: happy
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#define MAX 1000000
#define TRUE 1
#define FALSE 0

int isPrime(int num);

int main(void) {
    int count = 0;
    int num;
    int *arr = (int *)malloc(MAX * sizeof(int));
    if (arr == NULL) {
        printf("Error: Memory could not be allocated.\n");
        exit(1);
    }

    srand(time(NULL));
    for (int i = 0; i < MAX; i++) {
        num = rand() % MAX + 2;
        while (!isPrime(num)) {
            num = rand() % MAX + 2;
        }
        arr[i] = num;
        count++;
    }

    printf("Generated %d prime numbers:\n", count);
    for (int i = 0; i < count; i++) {
        printf("%d ", arr[i]);
    }

    free(arr);
    return 0;
}

int isPrime(int num) {
    if (num <= 1) {
        return FALSE;
    }

    for (int i = 2; i * i <= num; i++) {
        if (num % i == 0) {
            return FALSE;
        }
    }

    return TRUE;
}