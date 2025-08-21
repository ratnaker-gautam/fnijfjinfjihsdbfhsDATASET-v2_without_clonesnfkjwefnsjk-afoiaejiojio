//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000
#define MAX_NUM 1000

int main() {
    int arr[MAX_SIZE];
    int num;

    srand(time(NULL));

    printf("Enter the number of elements in the array (max %d): ", MAX_SIZE);
    scanf("%d", &num);

    for (int i = 0; i < num; i++) {
        arr[i] = rand() % MAX_NUM;
    }

    printf("Original array: ");
    for (int i = 0; i < num; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    bitwise_sort(arr, num);

    printf("Sorted array: ");
    for (int i = 0; i < num; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}

void bitwise_sort(int arr[], int n) {
    int i, j;
    int temp;

    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}