//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

int main() {
    int i, j, k, l, m, n, o, p;
    int arr[SIZE];
    int temp;
    int count = 0;
    int evenCount = 0;
    int oddCount = 0;

    srand(time(NULL));

    for(i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }

    printf("The original array is:\n");
    for(j = 0; j < SIZE; j++) {
        printf("%d ", arr[j]);
    }
    printf("\n");

    for(k = 0; k < SIZE - 1; k++) {
        for(l = 0; l < SIZE - k - 1; l++) {
            if(arr[l] > arr[l + 1]) {
                temp = arr[l];
                arr[l] = arr[l + 1];
                arr[l + 1] = temp;
            }
        }
    }

    printf("The sorted array is:\n");
    for(m = 0; m < SIZE; m++) {
        printf("%d ", arr[m]);
    }
    printf("\n");

    for(n = 0; n < SIZE; n++) {
        if(arr[n] % 2 == 0) {
            evenCount++;
        } else {
            oddCount++;
        }
    }

    printf("The number of even numbers in the array is: %d\n", evenCount);
    printf("The number of odd numbers in the array is: %d\n", oddCount);

    return 0;
}